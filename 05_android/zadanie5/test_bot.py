from bot import process

def check(name, condition):
    print(f"{name:30} {'OK' if condition else 'ОШИБКА'}")

sent = set()
check("Есть ключевое слово", process("anna", "какая цена?", sent) is not None)
check("Повторно не пишем", process("anna", "цена?", sent) is None)
check("Большие буквы", process("ivan", "ЦЕНА", sent) is not None)
check("Нет ключевого слова", process("olga", "красиво", sent) is None)
check("Пустой комментарий", process("petr", "", sent) is None)

input("Нажмите Enter")