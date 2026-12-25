import pathlib
pathlib.Path("tasks.txt").write_text("sum 1 2 3\nmax 4 9 2\nsum 10 -5\nmax -7 -3\n", encoding="utf-8")
print("tasks.txt создан")
