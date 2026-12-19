"""funzioni di servizio comuni ai moduli grafici (non fanno parte dell'interfaccia)"""
import types
import matplotlib.pyplot as plt


def _fine(fig, salva, mostra):
    """salva (se salva non e' None) e mostra la figura"""
    if salva:
        fig.savefig(salva)
    if mostra:
        plt.show()
    return fig


def riesporta(globs, *moduli):
    """porta nel pacchetto (globs = globals() del suo __init__) tutti i nomi pubblici dei moduli, tranne i moduli
    importati, e ne fa l'__all__: cosi' `from .eser3 import *` non nasconde i sotto-moduli"""
    nomi = []
    for m in moduli:
        for k, v in vars(m).items():
            if k.startswith("_") or isinstance(v, types.ModuleType):
                continue
            globs[k] = v
            if k not in nomi:
                nomi.append(k)
    globs["__all__"] = nomi
