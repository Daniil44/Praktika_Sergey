import pathlib, random, subprocess, time
here = pathlib.Path(__file__).parent
exe = next(p for p in (here / "core.exe", here / "core") if p.exists())
data = [random.randint(-10**6, 10**6) for _ in range(500_000)]
t = time.perf_counter()
out = subprocess.run([str(exe)], input="\n".join(map(str, data)), capture_output=True, text=True, check=True).stdout
cpp = [int(s) for s in out.split()]
t_cpp = time.perf_counter() - t
t = time.perf_counter(); py = sorted(data); t_py = time.perf_counter() - t
print(f"C++ (с передачей данных): {t_cpp:.3f} с\nPython sorted: {t_py:.3f} с\nСовпадают: {cpp == py}")
