#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include <cstdio>
#include <iostream>
#include <regex>
#include <string>
#include <vector>

int main() {
    // Русский текст в консоли
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);

    std::wregex re(L"^(\\d{4}-\\d{2}-\\d{2})_.*\\.(png|jpg)$");
    std::vector<std::wstring> names;

    // Ищем скриншоты в текущей папке
    WIN32_FIND_DATAW data;
    HANDLE h = FindFirstFileW(L"*", &data);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            std::wstring name = data.cFileName;
            if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                std::regex_match(name, re)) {
                names.push_back(name);
                std::wcout << name << L" -> " << name.substr(0, 10) << L"\n";
            }
        } while (FindNextFileW(h, &data));
        FindClose(h);
    }

    if (names.empty()) {
        std::wcout << L"Перемещать нечего\n";
    }
    else {
        std::wcout << L"Переместить файлов: " << names.size() << L"? (y/n): ";
        std::wstring answer;
        std::getline(std::wcin, answer);
        if (answer == L"y") {
            int done = 0;
            for (const auto& name : names) {
                std::wstring dir = name.substr(0, 10);
                CreateDirectoryW(dir.c_str(), nullptr);
                // MoveFileW не перезаписывает существующие файлы
                if (MoveFileW(name.c_str(), (dir + L"\\" + name).c_str())) ++done;
                else std::wcout << L"Не удалось (занят или уже есть): " << name << L"\n";
            }
            std::wcout << L"Перемещено: " << done << L"\n";
        }
    }

    std::wcout << L"Нажмите Enter для выхода";
    std::wstring pause;
    std::getline(std::wcin, pause);
}