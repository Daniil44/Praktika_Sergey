tasks = open("tasks.txt").read().splitlines()
answers = open("answers.txt").read().splitlines()

for task, ans in zip(tasks, answers):
    op, *nums = task.split()
    nums = [int(n) for n in nums]
    right = sum(nums) if op == "sum" else max(nums)
    print(f"{task:12} -> {ans:4} {'OK' if int(ans) == right else 'ОШИБКА'}")

print("Проверено:", len(answers), "из", len(tasks))
input("Нажмите Enter")