from pathlib import Path
tasks = Path("tasks.txt").read_text(encoding="utf-8").splitlines()
answers = Path("answers.txt").read_text().splitlines()
assert len(tasks) == len(answers), "не на все задания есть ответ"
for task, ans in zip(tasks, answers):
    op, *nums = task.split()
    expected = {"sum": sum, "max": max}[op](map(int, nums))
    print(f"{task:15} -> {ans:4} {'OK' if int(ans) == expected else 'ОШИБКА'}")
