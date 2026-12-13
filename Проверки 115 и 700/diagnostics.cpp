#include "Parm.cpp"
#include <string>
int main() {
    int passed = 0;
    try {
        std::wstring path(33000, L'x');
        Parm::sameFile(path.c_str(), L"local.txt");
    } catch (const Error::ERROR& e) {
        std::cout << e.id << " " << e.message << "\n";
        if (e.id == 115 && std::string(e.message) == "Не удалось проверить путь файла") ++passed;
    }
    LT::Entry entries[3]{};
    entries[0].lexema[0] = LEX_SHOW;
    entries[1].lexema[0] = LEX_PLUS;
    entries[1].sn = 2;
    entries[1].pos = 7;
    entries[2].lexema[0] = '>';
    LT::LexTable lt{3, 3, entries};
    IT::IdTable it{};
    try {
        PolishAll(lt, it);
    } catch (const Error::ERROR& e) {
        std::cout << e.id << " " << e.message << " " << e.inext.line << ":" << e.inext.col << "\n";
        if (e.id == 700 && e.inext.line == 2 && e.inext.col == 7 && std::string(e.message) == "Ошибка преобразования выражения в польскую запись") ++passed;
    }
    return passed == 2 ? 0 : 1;
}