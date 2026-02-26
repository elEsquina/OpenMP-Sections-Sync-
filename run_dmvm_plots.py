import argparse
import os
import re
import subprocess
import csv
import matplotlib.pyplot as plt

def run(cmd, env=None):
    p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, env=env, check=True)
    return p.stdout

def parse_time(s):
    m = re.search(r'time=([0-9\.eE+-]+)', s)
    if not m:
        raise ValueError('time not found')
    return float(m.group(1))

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--threads', type=str, default='1,2,4,8,16')
    ap.add_argument('--out_dir', type=str, default='TP4')
    args = ap.parse_args()
    os.makedirs(args.out_dir, exist_ok=True)
    bin_path = os.path.join(args.out_dir, 'ex4_dmvm')
    subprocess.run(['gcc', '-O2', '-fopenmp', 'TP4/ex4_dmvm.c', '-o', bin_path], check=True)
    threads = [int(x) for x in args.threads.split(',') if x.strip()]
    rows = []
    for version in [1, 3]:
        for t in threads:
            env = os.environ.copy()
            env['OMP_NUM_THREADS'] = str(t)
            out = run([bin_path, str(version)], env=env)
            tm = parse_time(out)
            rows.append((version, t, tm))
    csv_path = os.path.join(args.out_dir, 'dmvm_bench.csv')
    with open(csv_path, 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['version', 'threads', 'time'])
        for r in rows:
            w.writerow(r)
    data = {}
    for version, t, tm in rows:
        data.setdefault(version, {})[t] = tm
    for metric in ['time', 'speedup', 'eff']:
        plt.figure()
        for version in [1, 3]:
            times = data.get(version, {})
            if not times:
                continue
            xs = []
            ys = []
            base = times.get(1, None)
            for t in threads:
                if t in times:
                    xs.append(t)
                    if metric == 'time':
                        ys.append(times[t])
                    else:
                        if base is None:
                            ys.append(0.0)
                        else:
                            s = base / times[t]
                            ys.append(s if metric == 'speedup' else s / t)
            plt.plot(xs, ys, marker='o', label=f'version {version}')
        plt.xscale('log', base=2)
        plt.xticks(threads, [str(t) for t in threads])
        plt.xlabel('Threads')
        plt.ylabel('CPU time (s)' if metric == 'time' else ('Speedup' if metric == 'speedup' else 'Efficiency'))
        plt.title('DMVM ' + metric.capitalize())
        plt.legend()
        plt.tight_layout()
        name = f'tp4_dmvm_{metric}.png'
        plt.savefig(os.path.join(args.out_dir, name), dpi=150)
        plt.close()

if __name__ == '__main__':
    main()
