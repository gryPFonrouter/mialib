"""
Catene di Markov sul testo: sui caratteri (come i due programmi C) e sui token LaTeX (relazione.tex).
"sorgente" e' il nome di un file oppure direttamente il testo.
"""
import os
import re
from collections import Counter, defaultdict

import numpy as np

TOKEN_REGEX = re.compile(r'(\\[a-zA-Z]+\*?|\$\$|\$|\\.|[\{\}\[\]\(\)=+\-\*/^_&]|[^\s\\\{\}\[\]\(\)=+\-\*/^_&$]+|\s+)')


def leggi_testo(sorgente):
    """il contenuto del file `sorgente`, oppure `sorgente` stesso se non e' un file"""
    s = str(sorgente)
    if "\n" not in s and len(s) < 260:
        if os.path.isfile(s):
            with open(s, "r", encoding="utf-8", errors="replace") as f:
                return f.read()
        if s.lower().endswith((".txt", ".tex", ".md")):
            raise FileNotFoundError(s)
    return s


def genera_testo(sorgente, inizio="", n=None, ordine=None, seme=None):
    """inizio + n caratteri: si parte dal contesto piu' lungo (ordine, 10) e si scende fino a 1.
    Se il testo contiene \\begin{document} si usa solo il corpo e le graffe restano bilanciate."""
    corpus = leggi_testo(sorgente)
    latex = r"\begin{document}" in corpus
    if latex:
        corpus = corpus.split(r"\begin{document}", 1)[1]
    ordine = ordine or 10
    n = n or (1800 if latex else 400)
    if len(corpus) <= ordine:
        raise ValueError("testo troppo corto")
    rng = np.random.default_rng(seme)
    tabella = defaultdict(Counter)
    for k in range(1, ordine + 1):
        for i in range(len(corpus) - k):
            tabella[corpus[i:i + k]][corpus[i + k]] += 1
    out = list(inizio)
    graffe = 0
    for c in inizio:
        graffe = graffe + 1 if c == "{" else max(0, graffe - 1) if c == "}" else graffe
    for _ in range(n):
        scelto = None
        for k in range(min(ordine, len(out)), 0, -1):
            conta = tabella.get("".join(out[-k:]))
            if not conta:
                continue
            cand = sorted(c for c in conta if not (latex and c == "}" and graffe == 0))
            if not cand:
                continue
            freq = np.array([conta[c] for c in cand], dtype=float)
            scelto = cand[rng.choice(len(cand), p=freq / freq.sum())]
            break
        if scelto is None:
            scelto = " " if latex else corpus[rng.integers(len(corpus))]
        graffe = graffe + 1 if scelto == "{" else max(0, graffe - 1) if scelto == "}" else graffe
        out.append(scelto)
    if latex:
        out.append("}" * graffe)
    return "".join(out)


def segnaposto_numeri_latex(testo):
    """sostituisce i numeri con \\ph{...}, lasciando stare i comandi strutturali"""
    protetti = []

    def salva(match):
        protetti.append(match.group(0))
        return f"__PROT_{len(protetti)-1}__"

    pattern_protetti = re.compile(
        r'\\(?:includegraphics|vspace\*?|hspace\*?|setlength|geometry|titlespacing\*?)\s*(?:\[[^\]]*\])?\s*\{[^}]*\}|'
        r'\\(?:label|ref|eqref|cite|includegraphics)\{[^}]*\}|'
        r'\\sqrt\{(?:2|12)\}|'
        r'\\ph\{[^}]*\}|'
        r'\b(?:CI-\d+|B-\d+|PP\d+)\b'
    )
    numero = r'\d+(?:\.\d+)?(?:e[+-]?\d+)?'
    testo_temp = pattern_protetti.sub(salva, testo)
    # misure con incertezza: 15.17 \pm 0.05 -> \ph{15.17 \pm 0.05}
    testo_temp = re.sub(rf'(?<![a-zA-Z0-9_\\])({numero}\s*\\pm\s*{numero})(?![a-zA-Z0-9_])', r'\\ph{\1}', testo_temp)
    # primo argomento numerico di \SI{...}{...}
    testo_temp = re.sub(r'\\SI\{([^}\\]+)\}(\{[^}]*\})', r'\\SI{\\ph{\1}}\2', testo_temp)
    testo_temp = re.sub(r'\\ph\{[^}]*\}', salva, testo_temp)
    testo_temp = re.sub(rf'(?<![a-zA-Z0-9_\\.])({numero})(?![a-zA-Z0-9_])', r'\\ph{\1}', testo_temp)
    for i in reversed(range(len(protetti))):
        testo_temp = testo_temp.replace(f"__PROT_{i}__", protetti[i])
    return testo_temp


def _modello_token(corpo, ordine):
    tokens = TOKEN_REGEX.findall(corpo)
    model = [defaultdict(Counter) for _ in range(ordine + 1)]
    for order in range(1, ordine + 1):
        for i in range(len(tokens) - order):
            model[order][tuple(tokens[i:i + order])][tokens[i + order]] += 1
    return model


def _genera_sezione(model, prompt, max_tokens, temperatura, rng):
    out_tokens = TOKEN_REGEX.findall(prompt)
    brace_bal = sum(t.count('{') - t.count('}') for t in out_tokens)
    math_bal = out_tokens.count('$') % 2
    for _ in range(max_tokens):
        chosen = None
        for order in range(min(len(model) - 1, len(out_tokens)), 0, -1):
            counts = model[order].get(tuple(out_tokens[-order:]))
            if counts:
                cand = list(counts.keys())
                logits = np.log(np.array(list(counts.values()), dtype=float) + 1e-9) / temperatura
                probs = np.exp(logits - logits.max())
                pick = cand[rng.choice(len(cand), p=probs / probs.sum())]
                if pick == '}' and brace_bal <= 0:
                    continue
                # ferma la sezione se il modello sta per aprirne una nuova
                chosen = False if (pick == r'\section' and brace_bal == 0 and math_bal == 0) else pick
                break
        if not chosen:
            break
        brace_bal += chosen.count('{') - chosen.count('}')
        if chosen == '$':
            math_bal ^= 1
        out_tokens.append(chosen)
    if math_bal:
        out_tokens.append('$')
    if brace_bal > 0:
        out_tokens.append('}' * brace_bal)
    testo = "".join(out_tokens)
    # chiude gli ambienti rimasti aperti
    aperti = re.findall(r'\\begin\{([^}]+)\}', testo)
    chiusi = re.findall(r'\\end\{([^}]+)\}', testo)
    for env in reversed(aperti):
        if env in chiusi:
            chiusi.remove(env)
        else:
            testo += f"\n\\end{{{env}}}"
    return testo


def _prepara(sorgente):
    raw = leggi_testo(sorgente)
    preambolo, corpo = raw.split(r"\begin{document}", 1) if r"\begin{document}" in raw else ("", raw)
    corpo = re.sub(r'(?<!\\)%.*', '', corpo)
    corpo = corpo.replace(r"\begin{document}", "\n").replace(r"\end{document}", "\n")
    return preambolo, segnaposto_numeri_latex(corpo)


def genera_latex(sorgente, inizio, max_tokens=360, temperatura=0.65, ordine=4, seme=None):
    """testo LaTeX a partire da `inizio`, imparando dai token di `sorgente`; i numeri diventano \\ph{...}"""
    model = _modello_token(_prepara(sorgente)[1], ordine)
    return _genera_sezione(model, inizio, max_tokens, temperatura, np.random.default_rng(seme))


def genera_relazione(sorgente, sezioni, file="nuova_relazione.tex", frontespizio="", temperatura=0.65, seme=None):
    """nuovo documento LaTeX: preambolo di `sorgente`, frontespizio (il tuo testo) e una sezione per ogni
    (titolo, incipit) o (titolo, incipit, max_tokens). Lo salva in `file` e lo restituisce."""
    preambolo, corpo = _prepara(sorgente)
    model = _modello_token(corpo, 4)
    rng = np.random.default_rng(seme)
    pezzi = [_genera_sezione(model, "\\section{%s}\n%s" % (s[0], s[1]), s[2] if len(s) > 2 else 360,
                             temperatura, rng) for s in sezioni]
    documento = (preambolo + "\n\\begin{document}\n" + frontespizio + "\n" + "\n\n".join(pezzi)
                 + "\n\n\\end{document}\n")
    if file:
        with open(file, "w", encoding="utf-8") as f:
            f.write(documento)
    return documento
