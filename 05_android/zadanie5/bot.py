RULES = {
    "цена": "Цена курса — 1000 рублей.",
    "курс": "Расписание курса отправили вам.",
}

def process(user, comment, sent):
    text = comment.lower()
    for word, message in RULES.items():
        if word in text:
            if (user, word) in sent:
                return None                      # повторно не пишем
            sent.add((user, word))
            reply = f"@{user}, ответили вам в директ!"
            return reply, message
    return None                                  # нет ключевого слова

if __name__ == "__main__":
    sent = set()
    while True:
        user = input("Имя (пусто = выход): ").strip()
        if not user:
            break
        result = process(user, input("Комментарий: "), sent)
        if result:
            print("  Ответ под постом:", result[0])
            print("  Директ:", result[1])
        else:
            print("  Бот молчит")