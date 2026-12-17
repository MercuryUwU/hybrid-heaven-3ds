# Spinning banner glTF for the Hybrid Heaven emblem (hh_lib): analytic tube
# meshes for the two strands, rungs and halo, a UV sphere for the core.
import sys, json, math, numpy as np
sys.path.insert(0, '/tmp/icon/lib')
import hh_lib as L
out = sys.argv[1]
center = np.array([0, 0, 0.]); scale = 5.2; tilt = 0.25; period = 5.0; lift = 0.4
def tube(path, r, sides=8):
    P, N, F = [], [], []
    n = len(path)
    for i in range(n):
        t = path[min(i+1, n-1)] - path[max(i-1, 0)]; t /= np.linalg.norm(t)
        a = np.cross(t, [0, 1, 0]) if abs(t[1]) < 0.9 else np.cross(t, [1, 0, 0]); a /= np.linalg.norm(a)
        b = np.cross(t, a)
        for k in range(sides):
            th = 2*math.pi*k/sides; d = math.cos(th)*a + math.sin(th)*b
            P.append(path[i] + r*d); N.append(d)
    for i in range(n-1):
        for k in range(sides):
            a0 = i*sides + k; a1 = i*sides + (k+1) % sides; b0 = a0 + sides; b1 = a1 + sides
            F += [[a0, b0, a1], [a1, b0, b1]]
    # caps
    for end, sgn in ((0, -1), (n-1, 1)):
        c = len(P); P.append(path[end]); t = path[min(end+1, n-1)] - path[max(end-1, 0)]; t /= np.linalg.norm(t); N.append(sgn*t)
        for k in range(sides):
            a0 = end*sides + k; a1 = end*sides + (k+1) % sides
            F.append([c, a1, a0] if sgn < 0 else [c, a0, a1])
    return np.array(P), np.array(N), np.array(F)
def merge(parts):
    P, N, F = [], [], []; off = 0
    for p, n, f in parts: P.append(p); N.append(n); F.append(f + off); off += len(p)
    return np.concatenate(P), np.concatenate(N), np.concatenate(F)
def sphere(c, r, nu=16, nv=10):
    P, N, F = [], [], []
    for j in range(nv+1):
        ph = math.pi*j/nv
        for i in range(nu):
            th = 2*math.pi*i/nu; d = np.array([math.sin(ph)*math.cos(th), math.cos(ph), math.sin(ph)*math.sin(th)])
            P.append(c + r*d); N.append(d)
    for j in range(nv):
        for i in range(nu):
            a0 = j*nu + i; a1 = j*nu + (i+1) % nu; b0 = a0 + nu; b1 = a1 + nu
            F += [[a0, a1, b0], [a1, b1, b0]]
    return np.array(P), np.array(N), np.array(F)
def fix_winding(P, N, F):
    fn = np.cross(P[F[:,1]] - P[F[:,0]], P[F[:,2]] - P[F[:,0]])
    flip = (fn * N[F].mean(1)).sum(1) < 0
    F[flip] = F[flip][:, ::-1]; return F
rungs = []
for t in L.RUNG_T:
    i = int(round(t*L.N_SEG)); rungs.append(tube(np.linspace(L.SA[i], L.SB[i], 4), 0.055, 6))
halo = np.array([[0.6*math.cos(a), 0, 0.6*math.sin(a)] for a in np.linspace(0, 2*math.pi, 49)])
parts = [('StrandA', tube(L.SA, 0.12), (0.15, 0.85, 1.0, 1), 0.2),
         ('StrandB', tube(L.SB, 0.12), (0.95, 0.25, 0.85, 1), 0.2),
         ('Rungs', merge(rungs + [tube(halo, 0.035, 6)]), (1.0, 0.78, 0.3, 1), 0.2),
         ('Core', sphere(np.zeros(3), 0.42), (0.85, 0.88, 0.95, 1), 0.1)]
bin_ = bytearray(); bviews = []; accs = []; prims = []; materials = []
def add(data, target, comp, typ, count, mn=None, mx=None):
    while len(bin_) % 4: bin_.append(0)
    off = len(bin_); bin_.extend(data)
    bviews.append({'buffer': 0, 'byteOffset': off, 'byteLength': len(data), **({'target': target} if target else {})})
    a = {'bufferView': len(bviews)-1, 'componentType': comp, 'type': typ, 'count': count}
    if mn is not None: a['min'] = mn; a['max'] = mx
    accs.append(a); return len(accs) - 1
tot = 0
for nm, (P, N, F), col, rough in parts:
    F = fix_winding(P, N, F.copy()); tot += len(F)
    p = ((P - center) * scale).astype(np.float32); n = (N / np.linalg.norm(N, axis=1, keepdims=True)).astype(np.float32)
    idx = F.astype(np.uint16)
    pa = add(p.tobytes(), 34962, 5126, 'VEC3', len(p), p.min(0).tolist(), p.max(0).tolist())
    na = add(n.tobytes(), 34962, 5126, 'VEC3', len(n))
    ia = add(idx.tobytes(), 34963, 5123, 'SCALAR', idx.size)
    materials.append({'name': nm, 'pbrMetallicRoughness': {'baseColorFactor': list(col), 'metallicFactor': 0.0, 'roughnessFactor': rough}})
    prims.append({'attributes': {'POSITION': pa, 'NORMAL': na}, 'indices': ia, 'material': len(materials)-1})
print('tris', tot)
Nk = 12
times = np.array([period*i/Nk for i in range(Nk+1)], np.float32)
quats = np.array([[0, math.sin(math.pi*i/Nk), 0, math.cos(math.pi*i/Nk)] for i in range(Nk+1)], np.float32)
ta = add(times.tobytes(), None, 5126, 'SCALAR', len(times), [0.0], [float(period)])
qa = add(quats.tobytes(), None, 5126, 'VEC4', len(quats))
tq = [0, 0, math.sin(-tilt/2), math.cos(-tilt/2)]
g = {'asset': {'version': '2.0'}, 'scene': 0, 'scenes': [{'nodes': [0]}],
     'nodes': [{'name': 'tilt', 'rotation': tq, 'translation': [0, lift, 0], 'children': [1]}, {'name': 'spin', 'mesh': 0}],
     'meshes': [{'name': 'model', 'primitives': prims}], 'materials': materials,
     'animations': [{'name': 'spin', 'channels': [{'sampler': 0, 'target': {'node': 1, 'path': 'rotation'}}],
                     'samplers': [{'input': ta, 'output': qa, 'interpolation': 'LINEAR'}]}],
     'accessors': accs, 'bufferViews': bviews, 'buffers': [{'uri': 'hh.bin', 'byteLength': len(bin_)}]}
open(f'{out}/hh.bin', 'wb').write(bin_)
json.dump(g, open(f'{out}/hh.gltf', 'w'), indent=1)
