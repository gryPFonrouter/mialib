"""
Rete ricorrente sui caratteri, solo numpy (BPTT + Adagrad).
    rete = RNNCaratteri("dati.txt"); rete.addestra(); print(rete.generate("Nel mezzo "))
"""
import numpy as np

from .markov import leggi_testo


class RNNCaratteri:
    def __init__(self, sorgente="dati.txt", hidden_size=128, seq_length=32, learning_rate=1e-1, seme=42):
        self.text = leggi_testo(sorgente)
        if len(self.text) < 2:
            raise ValueError("testo troppo corto")
        self.chars = sorted(set(self.text))
        V = self.vocab_size = len(self.chars)
        H = self.hidden_size = hidden_size
        self.seq_length = min(seq_length, len(self.text) - 1)
        self.learning_rate = learning_rate
        self.char_to_ix = {ch: i for i, ch in enumerate(self.chars)}
        self.rng = np.random.default_rng(seme)
        # pesi: Wxh, Whh, Why, bh, by
        self.pesi = [self.rng.normal(0, 0.01, (H, V)), self.rng.normal(0, 0.01, (H, H)),
                     self.rng.normal(0, 0.01, (V, H)), np.zeros((H, 1)), np.zeros((V, 1))]
        self.memoria = [np.zeros_like(w) for w in self.pesi]

    def _x(self, i):
        x = np.zeros((self.vocab_size, 1))
        x[i] = 1.0
        return x

    def loss_and_grads(self, inputs, targets, hprev):
        Wxh, Whh, Why, bh, by = self.pesi
        xs, hs, ps = {}, {-1: np.copy(hprev)}, {}
        loss = 0.0
        for t in range(len(inputs)):
            xs[t] = self._x(inputs[t])
            hs[t] = np.tanh(Wxh @ xs[t] + Whh @ hs[t - 1] + bh)
            y = Why @ hs[t] + by
            exp_y = np.exp(y - np.max(y))
            ps[t] = exp_y / np.sum(exp_y)
            loss += -np.log(ps[t][targets[t], 0] + 1e-12)
        grad = [np.zeros_like(w) for w in self.pesi]
        dWxh, dWhh, dWhy, dbh, dby = grad
        dhnext = np.zeros_like(hs[0])
        for t in reversed(range(len(inputs))):
            dy = np.copy(ps[t])
            dy[targets[t]] -= 1.0
            dWhy += dy @ hs[t].T
            dby += dy
            dhraw = (1.0 - hs[t] * hs[t]) * (Why.T @ dy + dhnext)   # derivata di tanh
            dbh += dhraw
            dWxh += dhraw @ xs[t].T
            dWhh += dhraw @ hs[t - 1].T
            dhnext = Whh.T @ dhraw
        for dparam in grad:                                          # clipping dei gradienti
            np.clip(dparam, -5.0, 5.0, out=dparam)
        return loss, grad, hs[len(inputs) - 1]

    def addestra(self, n_steps=4000, stampa=800):
        """restituisce la loss media per carattere di ogni passo"""
        p, n = 0, self.seq_length
        hprev = np.zeros((self.hidden_size, 1))
        storia = []
        for step in range(n_steps):
            if p + n + 1 > len(self.text) or step == 0:
                hprev = np.zeros((self.hidden_size, 1))
                p = 0
            inputs = [self.char_to_ix[c] for c in self.text[p:p + n]]
            targets = [self.char_to_ix[c] for c in self.text[p + 1:p + n + 1]]
            loss, grad, hprev = self.loss_and_grads(inputs, targets, hprev)
            for param, dparam, mem in zip(self.pesi, grad, self.memoria):   # Adagrad
                mem += dparam * dparam
                param -= self.learning_rate * dparam / np.sqrt(mem + 1e-8)
            storia.append(float(loss) / n)
            if stampa and step % stampa == 0:
                print(f"Step {step} | Loss: {loss / n:.3f}")
            p += n
        return storia

    def generate(self, prompt, length=250, temperature=0.8):
        Wxh, Whh, Why, bh, by = self.pesi
        h = np.zeros((self.hidden_size, 1))
        valid = [c for c in prompt if c in self.char_to_ix] or [self.chars[0]]
        for ch in valid[:-1]:                       # riscalda lo stato nascosto sul prompt
            h = np.tanh(Wxh @ self._x(self.char_to_ix[ch]) + Whh @ h + bh)
        idx = self.char_to_ix[valid[-1]]
        result = list(valid)
        for _ in range(length):
            h = np.tanh(Wxh @ self._x(idx) + Whh @ h + bh)
            logits = (Why @ h + by).ravel() / temperature
            exp_l = np.exp(logits - np.max(logits))
            idx = self.rng.choice(self.vocab_size, p=exp_l / np.sum(exp_l))
            result.append(self.chars[idx])
        return "".join(result)
