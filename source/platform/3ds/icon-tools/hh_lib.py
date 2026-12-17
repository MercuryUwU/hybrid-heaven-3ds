# SDF ray-marcher: an original emblem for the Hybrid Heaven 3DS icon -- a
# glowing double helix (the game's genetic "hybrids") wound round a chrome core.
import numpy as np
from PIL import Image
def length(v): return np.sqrt((v*v).sum(-1))
def V(*a): return np.array(a, float)
def sph(p, c, r): return length(p - c) - r
def cap(p, a, b, r):
    pa = p - a; ba = b - a
    h = np.clip((pa*ba).sum(-1) / (ba*ba).sum(), 0, 1)
    return length(pa - ba*h[...,None]) - r
TILT = 0.32
H0, H1 = -1.7, 1.7      # helix height
R = 0.62                # helix radius
TURNS = 1.25
N_SEG = 48
def strand_pts(phase):
    t = np.linspace(0, 1, N_SEG + 1)
    a = 2*np.pi*TURNS*t + phase
    return np.stack([R*np.cos(a), H0 + (H1 - H0)*t, R*np.sin(a)], -1)
SA, SB = strand_pts(0.0), strand_pts(np.pi)
RUNG_T = np.linspace(0.06, 0.94, 11)
def rot(p):
    c, s = np.cos(TILT), np.sin(TILT)
    return np.stack([c*p[...,0] - s*p[...,1], s*p[...,0] + c*p[...,1], p[...,2]], -1)
def strand(q, S, r=0.12):
    d = np.full(q.shape[:-1], 1e9)
    for i in range(N_SEG):
        d = np.minimum(d, cap(q, S[i], S[i+1], r))
    return d
def rungs(q):
    d = np.full(q.shape[:-1], 1e9)
    for t in RUNG_T:
        i = int(round(t*N_SEG))
        d = np.minimum(d, cap(q, SA[i], SB[i], 0.055))
    return d
def core(q): return sph(q, V(0, 0, 0), 0.42)
def ring(q):
    # a thin halo round the core's equator
    x = np.sqrt(q[...,0]**2 + q[...,2]**2) - 0.6
    return np.sqrt(x*x + q[...,1]**2) - 0.035
def scene(p):
    q = rot(p)
    a = strand(q, SA); b = strand(q, SB); r = rungs(q); c = core(q); h = ring(q)
    d = np.minimum(np.minimum(a, b), np.minimum(np.minimum(r, c), h))
    mat = np.where(d == a, 1, np.where(d == b, 2, np.where(d == r, 3, np.where(d == c, 4, 5))))
    return d, mat
def normal(p):
    e = 1e-3; n = np.zeros_like(p)
    for i in range(3):
        o = np.zeros(3); o[i] = e
        n[...,i] = scene(p + o)[0] - scene(p - o)[0]
    return n / np.maximum(length(n)[...,None], 1e-9)
def render(W, H, eye, target, fov):
    f = target - eye; f /= np.linalg.norm(f)
    r = np.cross(f, [0, 1, 0]); r /= np.linalg.norm(r); u = np.cross(r, f)
    ys, xs = np.mgrid[0:H, 0:W]
    sx = (xs + 0.5 - W/2) / H * fov; sy = -(ys + 0.5 - H/2) / H * fov
    rd = f + sx[...,None]*r + sy[...,None]*u; rd /= length(rd)[...,None]
    ro = np.broadcast_to(eye, rd.shape).copy()
    t = np.zeros((H, W)); hit = np.zeros((H, W), bool)
    for _ in range(110):
        p = ro + rd*t[...,None]; d, _m = scene(p)
        hit |= d < 1e-3; t = np.where(hit, t, t + d*0.9); t = np.minimum(t, 30)
    p = ro + rd*t[...,None]; _, mat = scene(p); n = normal(p)
    L = np.array([-0.45, 0.75, 0.6]); L /= np.linalg.norm(L)
    diff = np.clip((n*L).sum(-1), 0, 1)[...,None]
    v = -rd; hv = L + v; hv /= length(hv)[...,None]
    nh = np.clip((n*hv).sum(-1), 0, 1)[...,None]
    ndv = np.clip((n*v).sum(-1), 0, 1)[...,None]
    fres = 0.04 + 0.96*(1 - ndv)**5
    amb = 0.25 + 0.12*n[...,1:2]
    def glow(c):   # emissive strand: bright face, saturated rim
        return V(*c)*(0.5 + 0.7*ndv**1.5) + nh**40*0.8 + V(1,1,1)*ndv**10*0.3
    cyan = glow((0.15, 0.85, 1.0))
    mag = glow((0.95, 0.25, 0.85))
    gold = V(1.0, 0.78, 0.3)*(amb + 0.9*diff) + nh**50 + fres*0.3
    # chrome: environment as a sky/ground gradient in the reflected direction
    refl = rd - 2*(rd*n).sum(-1)[...,None]*n
    env = np.where(refl[...,1:2] > 0, V(0.75, 0.82, 0.95)*(0.6 + 0.4*refl[...,1:2]), V(0.15, 0.12, 0.25))
    chrome = env*0.85 + nh**80*1.2 + fres*0.2
    col = np.where(mat[...,None] == 1, cyan, np.where(mat[...,None] == 2, mag, np.where(mat[...,None] == 3, gold, np.where(mat[...,None] == 4, chrome, gold))))
    col = np.clip(col, 0, 1) ** (1/1.4)
    rgba = np.concatenate([col, hit[...,None].astype(float)], -1)
    return Image.fromarray((rgba*255).astype(np.uint8), 'RGBA')
