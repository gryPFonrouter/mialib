"""
Percolazione: analisi (gp.py) - data collapse e Nelder-Mead.
Parte di mialib (vedi guida.md).
"""
import numpy as np


#########################################################################
# 5. PERCOLAZIONE: ANALISI (gp.py) - data collapse, Nelder-Mead
#########################################################################

# esponenti critici di riferimento per dimensione D (usati come punto di partenza dei fit)
init_by_dim = {
2: {"nu": 4.0 / 3.0, "gnu": 43.0 / 24.0, "bnu": 5.0 / 48.0},
3: {"nu": 0.8765,    "gnu": 2.046,       "bnu": 0.477},
4: {"nu": 0.689,     "gnu": 2.094,       "bnu": 0.953},
5: {"nu": 0.571,     "gnu": 2.075,       "bnu": 1.462},
}

# valori teorici/numerici di riferimento per dimensione D
teoria_db = {
2: {"pc": 0.592746, "nu": 4.0 / 3.0, "gamma": 43.0 / 18.0, "beta": 5.0 / 36.0, "df": 91.0 / 48.0, "tau": 187.0 / 91.0},
3: {"pc": 0.311608, "nu": 0.8765,    "gamma": 1.793,       "beta": 0.418,      "df": 2.523,      "tau": 2.189},
4: {"pc": 0.196886, "nu": 0.689,     "gamma": 1.443,       "beta": 0.657,      "df": 3.047,      "tau": 2.313},
5: {"pc": 0.140796, "nu": 0.571,     "gamma": 1.185,       "beta": 0.835,      "df": 3.538,      "tau": 2.413},
}

# curve_list = lista di tuple (L, p, S, P_inf, R), ognuna ordinata per p
# dispersione (varianza relativa) delle curve S(p,L)*L^(-gamma/nu) in funzione di (p-pc)*L^(1/nu): piu' e' piccola, meglio collassano
def dispersione_collapse_S(params, curve_list, prior=None):
    pc_c, nu_c, gnu_c = params
    if not (0.005 < pc_c < 0.995 and 0.25 < nu_c < 3.5 and 0.2 < gnu_c < 6.0):
        return 1e9
    inv_nu_c = 1.0 / nu_c
    x_min, x_max = -2.0, 2.0
    xs, ys = [], []
    for L_val, p_arr, S_arr, _, _ in curve_list:
        x_l = (p_arr - pc_c) * (L_val ** inv_nu_c)
        y_l = S_arr * (L_val ** (-gnu_c))
        x_min = max(x_min, x_l[0])
        x_max = min(x_max, x_l[-1])
        xs.append(x_l)
        ys.append(y_l)
    if x_max <= x_min + 1e-4:
        return 1e9
    x_grid = np.linspace(x_min, x_max, 120)
    y_mat = np.array([np.interp(x_grid, x_l, y_l) for x_l, y_l in zip(xs, ys)])
    y_mean = np.mean(y_mat, axis=0)
    mask = y_mean > 0.15 * np.max(y_mean)
    if np.sum(mask) < 10:
        return 1e9
    rel_var = np.var(y_mat[:, mask], axis=0) / (y_mean[mask] ** 2)
    loss = float(np.mean(rel_var))
    if prior is not None:
        pc_p, nu_p, gnu_p = prior
        loss += 0.05 * ((nu_c - nu_p) / max(nu_p, 0.1)) ** 2
        loss += 0.02 * ((gnu_c - gnu_p) / max(gnu_p, 0.1)) ** 2
    return loss


# come sopra ma per P_inf(p,L)*L^(beta/nu); si ottimizza solo beta/nu (bnu_c) con pc e nu fissati
def dispersione_collapse_P(bnu_c, pc_c, nu_c, curve_list, bnu_prior=None):
    if not (0.02 < bnu_c < 4.0):
        return 1e9
    inv_nu_c = 1.0 / nu_c
    x_min, x_max = -1.5, 2.5
    xs, ys = [], []
    for L_val, p_arr, _, P_arr, _ in curve_list:
        x_l = (p_arr - pc_c) * (L_val ** inv_nu_c)
        y_l = P_arr * (L_val ** bnu_c)
        x_min = max(x_min, x_l[0])
        x_max = min(x_max, x_l[-1])
        xs.append(x_l)
        ys.append(y_l)
    if x_max <= x_min + 1e-4:
        return 1e9
    x_grid = np.linspace(x_min, x_max, 120)
    y_mat = np.array([np.interp(x_grid, x_l, y_l) for x_l, y_l in zip(xs, ys)])
    y_mean = np.mean(y_mat, axis=0)
    mask = y_mean > 0.08 * np.max(y_mean)
    if np.sum(mask) < 10:
        return 1e9
    rel_var = np.var(y_mat[:, mask], axis=0) / (y_mean[mask] ** 2)
    loss = float(np.mean(rel_var))
    if bnu_prior is not None and bnu_prior > 0:
        loss += 0.03 * ((bnu_c - bnu_prior) / bnu_prior) ** 2
    return loss


# minimizzazione Nelder-Mead scritta a mano: x0 punto iniziale, steps passi iniziali del simplesso; ritorna (punto, valore)
def nelder_mead(func, x0, steps, max_iter=350, tol=1e-9):
    n = len(x0)
    simplex = [np.array(x0, dtype=float)]
    for i in range(n):
        pt = np.array(x0, dtype=float)
        pt[i] += steps[i]
        simplex.append(pt)
    vals = [func(pt) for pt in simplex]
    for _ in range(max_iter):
        order = np.argsort(vals)
        simplex = [simplex[i] for i in order]
        vals = [vals[i] for i in order]
        if vals[-1] - vals[0] < tol:
            break
        centroid = np.mean(simplex[:-1], axis=0)
        xr = centroid + (centroid - simplex[-1])
        vr = func(xr)
        if vals[0] <= vr < vals[-2]:
            simplex[-1], vals[-1] = xr, vr
        elif vr < vals[0]:
            xe = centroid + 2.0 * (xr - centroid)
            ve = func(xe)
            if ve < vr:
                simplex[-1], vals[-1] = xe, ve
            else:
                simplex[-1], vals[-1] = xr, vr
        else:
            xc = centroid + 0.5 * (simplex[-1] - centroid)
            vc = func(xc)
            if vc < vals[-1]:
                simplex[-1], vals[-1] = xc, vc
            else:
                for i in range(1, n + 1):
                    simplex[i] = simplex[0] + 0.5 * (simplex[i] - simplex[0])
                    vals[i] = func(simplex[i])
    return simplex[0], vals[0]
