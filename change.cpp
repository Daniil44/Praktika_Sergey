// Калькулятор сдачи (вариант 25). Расчёт монет ведётся в копейках.
#include <iostream>
#include <map>
#include <cmath>
#include <cstdlib>

// Сдача в рублях; -1, если денег не хватает или цена отрицательная
double change(double price, double paid) {
    if (price < 0 || paid < price) return -1;
    return std::llround((paid - price) * 100) / 100.0;
}

// Разложение суммы на купюры и монеты (номиналы в копейках)
std::map<int, int> coins(double amount) {
    std::map<int, int> result;
    long long rest = std::llround(amount * 100);
    for (int d : {500000, 200000, 100000, 50000, 20000, 10000, 5000,
        1000, 500, 200, 100, 50, 10, 5, 1})
        if (rest >= d) {
            result[d] = static_cast<int>(rest / d);
            rest %= d;
        }
    return result;
}

// Свой дополнительный метод: общее число купюр и монет
int count_pieces(const std::map<int, int>& c) {
    int n = 0;
    for (const auto& p : c) n += p.second;
    return n;
}

int main() {
    std::system("chcp 65001 > nul"); // русские буквы в консоли

    double price, paid;
    std::cout << "Цена и внесено: ";
    if (!(std::cin >> price >> paid) || price < 0 || paid < 0 ||
        price > 1e9 || paid > 1e9) {
        std::cout << "Ошибка ввода\n";
        return 1;
    }

    double c = change(price, paid);
    if (c < 0) {
        std::cout << "Недостаточно денег\n";
        return 2;
    }

    auto set = coins(c);
    std::cout << "Сдача: " << c << " руб.\n";
    for (auto it = set.rbegin(); it != set.rend(); ++it)
        std::cout << "  " << it->first / 100.0 << " руб. x " << it->second << "\n";
    std::cout << "Всего купюр и монет: " << count_pieces(set) << "\n";
}