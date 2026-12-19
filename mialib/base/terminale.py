"""
Input interattivo da terminale con valore predefinito e intervallo (game_of_life.py).
Parte di mialib (vedi guida.md).
"""


#########################################################################
# 3. INPUT INTERATTIVO DA TERMINALE (game_of_life.py)
#########################################################################

# chiede un intero con default e intervallo
def ask_int(prompt: str, default: int, min_val: int, max_val: int) -> int:
    while True:
        raw = input(f"{prompt} [{default}]: ").strip()
        if not raw:
            return default
        try:
            val = int(raw)
            if min_val <= val <= max_val:
                return val
        except ValueError:
            pass
        print(f"  Valore non valido. Inserisci un intero tra {min_val} e {max_val}.")

# chiede un float (accetta la virgola) con default e intervallo
def ask_float(prompt: str, default: float, min_val: float, max_val: float) -> float:
    while True:
        raw = input(f"{prompt} [{default}]: ").strip()
        if not raw:
            return default
        try:
            val = float(raw.replace(",", "."))
            if min_val <= val <= max_val:
                return val
        except ValueError:
            pass
        print(f"  Valore non valido. Inserisci un numero tra {min_val} e {max_val}.")

# chiede si'/no con default
def ask_bool(prompt: str, default: bool) -> bool:
    hint = "s" if default else "n"
    while True:
        raw = input(f"{prompt} (s/n) [{hint}]: ").strip().lower()
        if not raw:
            return default
        if raw in ("s", "si", "sì", "y", "yes"):
            return True
        if raw in ("n", "no"):
            return False
        print("  Rispondi con 's' (sì) oppure 'n' (no).")

# chiede un carattere con default
def ask_char(prompt: str, default: str) -> str:
    raw = input(f"{prompt} [{default}]: ")
    return raw[0] if raw else default
