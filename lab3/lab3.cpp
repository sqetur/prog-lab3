#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <vector>
#include <clocale>
using namespace std;

const int MAX_WORDS = 50;  // максимум слов в последовательности
const int MAX_LEN = 10;    // максимум символов в слове

vector<string> words;      // слова (в нижнем регистре, без пробелов и знаков)
string rawText = "";       // введённая пользователем сырая строка  

bool isUpper(char c) { return c >= 'A' && c <= 'Z'; }
bool isLower(char c) { return c >= 'a' && c <= 'z'; }
bool isLetter(char c) { return isUpper(c) || isLower(c); }
bool isDigit(char c) { return c >= '0' && c <= '9'; }
bool isPunct(char c) { return c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':'; }
bool isWordChar(char c) { return isLetter(c) || isDigit(c); }
char toLowerCh(char c) {
    if (isUpper(c)) return (char)(c - 'A' + 'a');
    return c;
}
char toUpperCh(char c) {
    if (isLower(c)) return (char)(c - 'a' + 'A');
    return c;
}
// поиск символа c в строке s
bool contains(const string& s, char c) {
    for (int i = 0; i < (int)s.length(); ++i)
        if (s[i] == c) return true;
    return false;
}

bool lessThan(const string& a, const string& b) {
    int la = a.length(), lb = b.length();
    int m = la;
    if (lb < m) m = lb;
    for (int i = 0; i < m; ++i)
        if (a[i] != b[i]) return a[i] < b[i];
    return la < lb;
}

void printList(const vector<string>& arr) {
    int k = arr.size();
    for (int i = 0; i < k; ++i) {
        cout << arr[i];
        if (i + 1 < k) cout << ' ';
    }
    cout << endl;
}

int readInt() {
    string line;
    if (!getline(cin, line)) return 0; 
    int v = 0;
    bool any = false;
    for (int i = 0; i < (int)line.length(); ++i) {
        if (isDigit(line[i])) { v = v * 10 + (line[i] - '0'); any = true; }
        else if (line[i] != ' ') return -1;
    }
    if (!any) return -1;
    return v;
}

// этап 1 ввод последовательности
bool splitToWords(const string& raw) {
    words.clear();
    string cur = "";
    int n = raw.length();
    for (int i = 0; i <= n; ++i) {
        char c = (i < n) ? raw[i] : ' ';
        if (isWordChar(c)) {
            cur += toLowerCh(c);
            if ((int)cur.length() > MAX_LEN) {
                cout << "Ошибка: слово длиннее " << MAX_LEN << " символов." << endl;
                return false;
            }
        }
        else {
            if (c != ' ' && c != '\t' && !isPunct(c)) {
                cout << "Ошибка: недопустимый символ '" << c << "'." << endl;
                return false;
            }
            if (cur.length() > 0) {
                if ((int)words.size() == MAX_WORDS) {
                    cout << "Ошибка: больше " << MAX_WORDS << " слов." << endl;
                    return false;
                }
                words.push_back(cur);
                cur = "";
            }
        }
    }
    if (words.empty()) {
        cout << "Ошибка: в строке нет слов." << endl;
        return false;
    }
    return true;
}

void inputSequence() {
    cout << "Способ ввода: 1 - с клавиатуры, 2 - из файла: ";
    int way = readInt();
    string line = "";

    if (way == 1) {
        cout << "Введите слова через пробелы на латинице, в конце точка:" << endl;
        getline(cin, line);
    }
    else if (way == 2) {
        cout << "Имя файла: ";
        string name;
        getline(cin, name);
        ifstream f(name.c_str());
        if (!f.is_open()) {
            cout << "Не удалось открыть файл." << endl;
            return;
        }
        string part;
        while (getline(f, part)) {
            line += part;
            line += ' ';
        }
        f.close();
    }
    else {
        cout << "Нет такого способа." << endl;
        return;
    }

    if (splitToWords(line)) {
        rawText = line;
        cout << "Принято слов: " << words.size() << endl;
    }
    else {
        words.clear();
    }
}

// этап 2 редактирование текста
string editText(const string& raw) {
    string res = "";
    int n = raw.length();
    int i = 0;
    while (i < n) {
        char c = raw[i];
        if (isWordChar(c)) {
            string w = "";
            bool first = true;
            while (i < n && isWordChar(raw[i])) {
                if (first) w += toUpperCh(raw[i]);
                else       w += toLowerCh(raw[i]);
                first = false;
                ++i;
            }
            if (res.length() > 0) res += ' ';   // ровно один пробел между словами
            res += w;
        }
        else if (isPunct(c)) {
            int j = i;
            while (j < n && isPunct(raw[j])) ++j;
            int run = j - i;
            int L = res.length();
            if (L > 0 && !isPunct(res[L - 1])) {
                bool ellipsis = (run == 3 && raw[i] == '.' && raw[i + 1] == '.' && raw[i + 2] == '.');
                if (ellipsis) res += "...";
                else          res += raw[i];
            }
            i = j;
        }
        else {
            ++i;
        }
    }
    // в конце должна стоять точка
    int L = res.length();
    if (L > 0 && res[L - 1] != '.') {
        if (isPunct(res[L - 1])) {    // замена чужого знака на точку
            string t = "";
            for (int k = 0; k < L - 1; ++k) t += res[k];
            res = t;
        }
        res += '.';
    }
    return res;
}

void showEdited() {
    cout << "Исходная строка:      [" << rawText << "]" << endl;
    cout << "После редактирования: [" << editText(rawText) << "]" << endl;
}

// этап 3 задания на выборку слов
void task3_1() {   // обратный порядок
    for (int i = (int)words.size() - 1; i >= 0; --i) {
        cout << words[i];
        if (i > 0) cout << ' ';
    }
    cout << endl;
}
void task3_2() {   // алфавитный порядок (сортировка вставками)
    vector<string> tmp = words;
    int n = tmp.size();
    for (int i = 1; i < n; ++i) {
        string key = tmp[i];
        int j = i - 1;
        while (j >= 0 && lessThan(key, tmp[j])) {
            tmp[j + 1] = tmp[j];
            --j;
        }
        tmp[j + 1] = key;
    }
    printList(tmp);
}

bool hasDigit(const string& w) {
    for (int i = 0; i < (int)w.length(); ++i)
        if (isDigit(w[i])) return true;
    return false;
}
bool hasLetter(const string& w) {
    for (int i = 0; i < (int)w.length(); ++i)
        if (isLetter(w[i])) return true;
    return false;
}

void task3_3() {   // слова без цифр
    int k = 0;
    for (int i = 0; i < (int)words.size(); ++i)
        if (!hasDigit(words[i])) { cout << words[i] << ' '; ++k; }
    if (k == 0) cout << "(таких слов нет)";
    cout << endl;
}

void task3_4() {   // слова с одинаковыми буквами
    int k = 0;
    for (int i = 0; i < (int)words.size(); ++i) {
        const string& w = words[i];
        bool found = false;
        for (int a = 0; a < (int)w.length() && !found; ++a)
            for (int b = a + 1; b < (int)w.length(); ++b)
                if (isLetter(w[a]) && w[a] == w[b]) { found = true; break; }
        if (found) { cout << w << ' '; ++k; }
    }
    if (k == 0) cout << "(таких слов нет)";
    cout << endl;
}

void task3_5() {   // первая буква встречается в слове ещё раз
    int k = 0;
    for (int i = 0; i < (int)words.size(); ++i) {
        const string& w = words[i];
        if (!isLetter(w[0])) continue;      // слово начинается с цифры -> первой буквы нет
        bool found = false;
        for (int j = 1; j < (int)w.length(); ++j)
            if (w[j] == w[0]) { found = true; break; }
        if (found) { cout << w << ' '; ++k; }
    }
    if (k == 0) cout << "(таких слов нет)";
    cout << endl;
}

void task3_6() {   // сначала только буквы, потом только цифры, потом смешанные
    cout << "Только буквы:   ";
    for (int i = 0; i < (int)words.size(); ++i)
        if (hasLetter(words[i]) && !hasDigit(words[i])) cout << words[i] << ' ';
    cout << endl << "Только цифры:   ";
    for (int i = 0; i < (int)words.size(); ++i)
        if (!hasLetter(words[i]) && hasDigit(words[i])) cout << words[i] << ' ';
    cout << endl << "Буквы и цифры:  ";
    for (int i = 0; i < (int)words.size(); ++i)
        if (hasLetter(words[i]) && hasDigit(words[i])) cout << words[i] << ' ';
    cout << endl;
}


void task4_1() {   // первая буква -> прописная
    vector<string> tmp = words;
    for (int i = 0; i < (int)tmp.size(); ++i)
        tmp[i][0] = toUpperCh(tmp[i][0]);
    printList(tmp);
}

void task4_2() {   // длина каждого слова
    for (int i = 0; i < (int)words.size(); ++i)
        cout << words[i] << " - " << words[i].length() << endl;
}

void task4_3() {   // удалить заданные символы
    cout << "Какие буквы/цифры удалить (например abc12): ";
    string del;
    getline(cin, del);
    for (int i = 0; i < (int)words.size(); ++i) {
        string w = "";
        for (int j = 0; j < (int)words[i].length(); ++j)
            if (!contains(del, words[i][j])) w += words[i][j];
        if (w.length() == 0) w = "(пусто)";
        cout << w << ' ';
    }
    cout << endl;
}

void task4_4() {   // цифры -> буквы (1->a ... 9->i), 0 остаётся как есть
    for (int i = 0; i < (int)words.size(); ++i) {
        string w = "";
        for (int j = 0; j < (int)words[i].length(); ++j) {
            char c = words[i][j];
            if (c >= '1' && c <= '9') w += (char)('a' + (c - '1'));
            else w += c;
        }
        cout << w << ' ';
    }
    cout << endl;
}

void task4_5() {   // цифры в конец слова (порядок сохраняется)
    for (int i = 0; i < (int)words.size(); ++i) {
        string w = "";
        for (int j = 0; j < (int)words[i].length(); ++j)   // сначала буквы
            if (!isDigit(words[i][j])) w += words[i][j];
        for (int j = 0; j < (int)words[i].length(); ++j)   // потом цифры
            if (isDigit(words[i][j])) w += words[i][j];
        cout << w << ' ';
    }
    cout << endl;
}

void task4_6() {   // вертикально, одна буква в строке, слова разделены пустой строкой
    for (int i = 0; i < (int)words.size(); ++i) {
        for (int j = 0; j < (int)words[i].length(); ++j)
            cout << words[i][j] << endl;
        cout << endl;
    }
}

void task4_7() {   // 2 или 3 колонки, выравнивание по правому краю
    int cols = ((int)words.size() <= 10) ? 2 : 3;
    int width[3] = { 0, 0, 0 };
    for (int i = 0; i < (int)words.size(); ++i) {
        int c = i % cols;
        if ((int)words[i].length() > width[c]) width[c] = words[i].length();
    }
    for (int i = 0; i < (int)words.size(); ++i) {
        int c = i % cols;
        int spaces = width[c] - (int)words[i].length();
        for (int s = 0; s < spaces; ++s) cout << ' ';
        cout << words[i];
        if (c == cols - 1 || i == (int)words.size() - 1) cout << endl;
        else cout << "  ";
    }
}

// Линейный (наивный) поиск, O(n*m)
// для пустого образца и образца длиннее текста возвращается 0
int searchNaive(const string& t, const string& p, int* res) {
    int n = t.length(), m = p.length(), cnt = 0;
    if (m == 0 || m > n) return 0;
    for (int i = 0; i + m <= n; ++i) {
        int j = 0;
        while (j < m && t[i + j] == p[j]) ++j;
        if (j == m) res[cnt++] = i;
    }
    return cnt;
}

// КМП (Кнут-Моррис-Пратт), O(n+m)
int searchKMP(const string& t, const string& p, int* res) {
    int n = t.length(), m = p.length(), cnt = 0;
    if (m == 0 || m > n) return 0;   // иначе pi[0] вышел бы за границы массива
    int* pi = new int[m];
    pi[0] = 0;
    for (int i = 1; i < m; ++i) {
        int k = pi[i - 1];
        while (k > 0 && p[i] != p[k]) k = pi[k - 1];
        if (p[i] == p[k]) ++k;
        pi[i] = k;
    }
    // проход по тексту k это сколько символов образца сейчас совпало
    int k = 0;
    for (int i = 0; i < n; ++i) {
        while (k > 0 && t[i] != p[k]) k = pi[k - 1];
        if (t[i] == p[k]) ++k;
        if (k == m) {
            res[cnt++] = i - m + 1;
            k = pi[k - 1];
        }
    }
    delete[] pi;
    return cnt;
}

// Бойер-Мур: «плохой символ» + «хороший суффикс»
int searchBM(const string& t, const string& p, int* res) {
    int n = t.length(), m = p.length(), cnt = 0;
    if (m == 0 || m > n) return 0;
    // таблица плохого символа
    int bad[256];
    for (int i = 0; i < 256; ++i) bad[i] = -1;
    for (int i = 0; i < m; ++i) bad[(unsigned char)p[i]] = i;
    // таблица хорошего суффикса
    int* shift = new int[m + 1];
    int* border = new int[m + 1];
    for (int i = 0; i <= m; ++i) shift[i] = 0;
    // случай 1: такой же суффикс встречается в образце левее
    int i = m, j = m + 1;
    border[i] = j;
    while (i > 0) {
        while (j <= m && p[i - 1] != p[j - 1]) {
            if (shift[j] == 0) shift[j] = j - i;
            j = border[j];
        }
        --i; --j;
        border[i] = j;
    }
    // случай 2: часть суффикса совпадает с префиксом образца
    j = border[0];
    for (i = 0; i <= m; ++i) {
        if (shift[i] == 0) shift[i] = j;
        if (i == j) j = border[j];
    }

    int s = 0;   // сдвиг образца относительно начала текста; сравнение идёт справа налево
    while (s + m <= n) {
        int k = m - 1;
        while (k >= 0 && p[k] == t[s + k]) --k;
        if (k < 0) {
            res[cnt++] = s;
            s += shift[0];
        }
        else {
            int byBad = k - bad[(unsigned char)t[s + k]];
            int byGood = shift[k + 1];
            s += (byBad > byGood) ? byBad : byGood;
        }
    }
    delete[] shift;
    delete[] border;
    return cnt;
}

// одинаковые ли списки позиций
bool sameResults(const int* a, int ca, const int* b, int cb) {
    if (ca != cb) return false;
    for (int i = 0; i < ca; ++i)
        if (a[i] != b[i]) return false;
    return true;
}

void printPositions(const char* name, const int* r, int c) {
    cout << name << ": найдено " << c << ", позиции: ";
    if (c == 0) cout << "-";
    for (int i = 0; i < c; ++i) cout << r[i] << ' ';
    cout << endl;
}

void task5() {
    // поиск в тексте из слов (строчные буквы), записанных через пробел
    string text = "";
    for (int i = 0; i < (int)words.size(); ++i) {
        if (i > 0) text += ' ';
        text += words[i];
    }
    cout << "Текст для поиска: [" << text << "]" << endl;
    cout << "Введите подстроку: ";
    string pat;
    getline(cin, pat);
    int n = text.length(), m = pat.length();
    if (m == 0) { cout << "Пустая подстрока." << endl; return; }
    if (m > n) { cout << "Подстрока длиннее текста." << endl; return; }

    int* r1 = new int[n];
    int* r2 = new int[n];
    int* r3 = new int[n];
    int c1 = searchNaive(text, pat, r1);
    int c2 = searchKMP(text, pat, r2);
    int c3 = searchBM(text, pat, r3);

    printPositions("Линейный ", r1, c1);
    printPositions("КМП      ", r2, c2);
    printPositions("Бойер-Мур", r3, c3);
    if (sameResults(r1, c1, r2, c2) && sameResults(r1, c1, r3, c3))
        cout << "Результаты всех трёх алгоритмов совпадают." << endl;
    else
        cout << "ВНИМАНИЕ: результаты различаются!" << endl;
    delete[] r1; delete[] r2; delete[] r3;
}


unsigned long long seed = 12345;
int nextRandom(int k) {               // генератор псевдослучайных чисел
    seed = seed * 6364136223846793005ULL + 1442695040888963407ULL;
    return (int)((seed >> 33) % k);
}

typedef chrono::steady_clock Clock;

void task6() {
    int sizes[4] = { 1000, 10000, 100000, 1000000 };
    int plens[3] = { 3, 10, 50 };
    int alphabets[2] = { 4, 26 };

    for (int a = 0; a < 2; ++a) {
        cout << endl << "Алфавит: " << alphabets[a] << " букв. Время одного поиска, мкс (среднее по прогонам)." << endl;
        cout << "Текст\tОбразец\tПрогонов\tЛинейный\tКМП\tБойер-Мур\tСовпало" << endl;
        for (int si = 0; si < 4; ++si) {
            int n = sizes[si];
            // генерация текста
            string text = "";
            for (int i = 0; i < n; ++i) text += (char)('a' + nextRandom(alphabets[a]));
            int* r1 = new int[n];
            int* r2 = new int[n];
            int* r3 = new int[n];
            int runs = 5000000 / n;
            if (runs < 1) runs = 1;

            for (int pi = 0; pi < 3; ++pi) {
                int m = plens[pi];
                // образец из середины текста, чтобы было хотя бы одно вхождение
                string pat = "";
                for (int i = 0; i < m; ++i) pat += text[n / 2 + i];

                // сначала по одному запуску каждого алгоритма: позиции должны совпасть
                int c1 = searchNaive(text, pat, r1);
                int c2 = searchKMP(text, pat, r2);
                int c3 = searchBM(text, pat, r3);
                bool ok = sameResults(r1, c1, r2, c2) && sameResults(r1, c1, r3, c3);

                auto t0 = Clock::now();
                for (int r = 0; r < runs; ++r) c1 = searchNaive(text, pat, r1);
                auto t1 = Clock::now();
                for (int r = 0; r < runs; ++r) c2 = searchKMP(text, pat, r2);
                auto t2 = Clock::now();
                for (int r = 0; r < runs; ++r) c3 = searchBM(text, pat, r3);
                auto t3 = Clock::now();

                double d1 = chrono::duration<double, micro>(t1 - t0).count() / runs;
                double d2 = chrono::duration<double, micro>(t2 - t1).count() / runs;
                double d3 = chrono::duration<double, micro>(t3 - t2).count() / runs;
                cout << n << "\t" << m << "\t" << runs << "\t\t"
                    << d1 << "\t\t" << d2 << "\t" << d3 << "\t\t"
                    << (ok ? "да" : "НЕТ") << endl;
            }
            delete[] r1; delete[] r2; delete[] r3;
        }
    }
}


void task7() {
    vector<string> result;
    for (int i = 0; i < (int)words.size(); ++i) {
        bool seen = false;
        for (int j = 0; j < i; ++j)
            if (words[j] == words[i]) { seen = true; break; }
        if (!seen) result.push_back(words[i]);
    }
    cout << "Было слов: " << words.size() << ", стало: " << result.size() << endl;
    printList(result);
}

bool haveWords() {
    if (words.empty()) {
        cout << "Сначала введите последовательность (пункт 1).\n";
        return false;
    }
    return true;
}

void menuSelect() {
    cout << "1 - обратный порядок\n";
    cout << "2 - алфавитный порядок\n";
    cout << "3 - слова без цифр\n";
    cout << "4 - слова с одинаковыми буквами\n";
    cout << "5 - первая буква встречается ещё раз\n";
    cout << "6 - группы: буквы / цифры / смешанные\n";
    cout << "Выбор: ";
    int c = readInt();
    cout << endl;
    switch (c) {
    case 1: task3_1(); break;
    case 2: task3_2(); break;
    case 3: task3_3(); break;
    case 4: task3_4(); break;
    case 5: task3_5(); break;
    case 6: task3_6(); break;
    default: cout << "Нет такого пункта." << endl;
    }
}
void menuTransform() {
    cout << "1 - первая буква прописная\n";
    cout << "2 - длина каждого слова\n";
    cout << "3 - удалить символы\n";
    cout << "4 - цифры -> буквы\n";
    cout << "5 - цифры в конец слова\n";
    cout << "6 - вертикальный вывод\n";
    cout << "7 - колонки с выравниванием вправо\n";
    cout << "Выбор: ";
    int c = readInt();
    cout << endl;
    switch (c) {
    case 1: task4_1(); break;
    case 2: task4_2(); break;
    case 3: task4_3(); break;
    case 4: task4_4(); break;
    case 5: task4_5(); break;
    case 6: task4_6(); break;
    case 7: task4_7(); break;
    default: cout << "Нет такого пункта." << endl;
    }
}

int main() {
    setlocale(0, "");
    int choice;
    do {
        cout << endl;
        cout << "0 - Выход\n";
        cout << "1 - Ввод последовательности\n";
        cout << "2 - Редактирование текста\n";
        cout << "3 - Выборка слов по критериям\n";
        cout << "4 - Преобразование слов\n";
        cout << "5 - Поиск подстроки в тексте\n";
        cout << "6 - Сравнение скорости поиска\n";
        cout << "7 - Удаление дубликатов слов\n";
        cout << "Выбор: ";
        choice = readInt();
        cout << endl;
        switch (choice) {
        case 0:
            cout << "Завершение программы.." << endl; break;
        case 1:
            inputSequence(); break;
        case 2:
            if (haveWords()) showEdited(); break;
        case 3:
            if (haveWords()) menuSelect(); break;
        case 4:
            if (haveWords()) menuTransform(); break;
        case 5:
            if (haveWords()) task5(); break;
        case 6:
            task6(); break;
        case 7:
            if (haveWords()) task7(); break;
        default:
            cout << "В меню нет такого действия." << endl;
        }
    } while (choice != 0);
    return 0;
}