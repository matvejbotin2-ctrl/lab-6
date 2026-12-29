#include "labaratornaya8.hpp"
#include "funk.hpp"

#include <fstream>  // Библиотека для работы с файлами (ifstream, ofstream)
#include <iostream> // Библиотека для ввода и вывода в консоль (cin, cout, cerr)
#include <string>   // Библиотека для работы со строками (string)

// Подключаем стандартные имена, чтобы не писать каждый раз std::
using std::cout; using std::cin; using std::cerr; using std::endl;
using std::string; using std::ifstream; using std::ofstream; using std::getline;

const int MAX = 10000; // Максимальное количество слов в тексте

// Проверяет, является ли символ английской буквой (маленькой или большой)
bool letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Переводит заглавную английскую букву в маленькую (остальные символы не трогает)
char lower(char c) {
    return (c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c;
}

// Переводит маленькую английскую букву в заглавную (остальные символы не трогает)
char upper(char c) {
    return (c >= 'a' && c <= 'z') ? c - 'a' + 'A' : c;
}

// Проверяет, является ли буква гласной (сначала приводим к нижнему регистру)
bool vowel(char c) {
    c = lower(c);
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

// Меняет местами две строки по ссылке (&), чтобы изменять сами ячейки массива, а не копии
void swapWords(string& a, string& b) {
    string t = a;
    a = b;
    b = t;
}

// Разрезает сплошной текст на отдельные слова в нижнем регистре и возвращает их количество
int getWords(string text, string w[]) {
    int k = 0;               // Счетчик найденных слов
    string s = "";           // Временная строка для сборки текущего слова
    int len = text.size();   // Длина всего текста

    // Идем до len включительно, чтобы в конце подставить пробел и сохранить последнее слово
    for (int i = 0; i <= len; ++i) {
        char c = (i < len) ? text[i] : ' '; // Берем символ текста или искусственный пробел в конце

        if (letter(c)) {
            s += lower(c);   // Если буква — переводим в нижний регистр и добавляем к слову
        } else if (s != "") {
            // Если встретился разделитель, а слово не пустое — сохраняем его в массив
            if (k < MAX) {
                w[k] = s;
                ++k;
            }
            s = "";          // Очищаем копилку для следующего слова
        }
    }

    return k; // Возвращаем общее количество найденных слов
}

// =========================================================================
// ЗАДАНИЕ 1: Слова из тех же букв, что и заданное слово, плюс одна любая
// =========================================================================

// Проверяет, состоит ли слово w из всех букв слова base + ровно 1 дополнительная буква
bool matchesBasePlusOne(string w, string base) {
    // Длина проверяемого слова обязана быть ровно на 1 символ больше заданного
    if (w.size() != base.size() + 1) return false;

    int countW[26] = {0};    // Счетчик количества каждой буквы (a-z) в слове w
    int countBase[26] = {0}; // Счетчик количества каждой буквы (a-z) в заданном слове base

    // Подсчитываем, сколько раз каждая буква встречается в обоих словах
    for (int i = 0; i < w.size(); ++i) countW[lower(w[i]) - 'a']++;
    for (int i = 0; i < base.size(); ++i) countBase[lower(base[i]) - 'a']++;

    int extraLetters = 0;    // Счетчик лишних (добавленных) букв
    for (int i = 0; i < 26; ++i) {
        // Если какой-то буквы в w меньше, чем в base — слово точно не подходит
        if (countW[i] < countBase[i]) return false;
        // Суммируем разницу (сколько лишних копий этой буквы есть в w)
        extraLetters += (countW[i] - countBase[i]);
    }

    return extraLetters == 1; // Возвращаем true, только если лишняя буква ровно одна
}

void task9() {
    printTitle("ЗАДАНИЕ 1. СЛОВА + 1 БУКВА");

    int n;
    cout << "Введите N (<= 2000): ";
    cin >> n;

    string targetWord;
    cout << "Введите заданное слово: ";
    cin >> targetWord;
    cin.ignore(); // Удаляем символ переноса строки из буфера, чтобы не мешать getline в task10

    // Переводим заданное слово в нижний регистр для корректного сравнения
    for (int i = 0; i < targetWord.size(); ++i) {
        targetWord[i] = lower(targetWord[i]);
    }

    ifstream in("input.txt"); // Открываем входной файл для чтения
    if (!in.is_open()) {
        cerr << "Нет input.txt" << endl;
        return;
    }

    // Считываем весь файл построчно и склеиваем в одну строку через пробел
    string text = "", line;
    while (getline(in, line)) text += line + " ";

    string w[MAX];
    int k = getWords(text, w); // Извлекаем все слова из текста

    int m = 0; // Счетчик уникальных подходящих слов
    for (int i = 0; i < k; ++i) {
        // Пропускаем слова, которые не подходят под условие
        if (!matchesBasePlusOne(w[i], targetWord)) continue;

        // Проверяем, не добавляли ли мы уже это слово ранее (защита от дубликатов)
        bool dup = false;
        for (int j = 0; j < m; ++j)
            if (w[i] == w[j]) dup = true;

        // Если слово уникальное — сохраняем его в начало массива w
        if (!dup) {
            w[m] = w[i];
            ++m;
        }
    }

    // Сортируем отобранные слова по невозрастанию длины (от длинных к коротким)
    for (int i = 0; i < m - 1; ++i)
        for (int j = i + 1; j < m; ++j)
            if (w[i].size() < w[j].size()) swapWords(w[i], w[j]);

    ofstream out("output1.txt"); // Открываем файл для записи результата
    if (!out.is_open()) {
        cerr << "Нет output1.txt" << endl;
        return;
    }

    // Записываем в файл не более N слов (и не больше, чем реально нашлось)
    for (int i = 0; i < n && i < m; ++i) out << w[i] << endl;
    cout << "Готово! Найдено слов: " << ((n < m) ? n : m) << " (записано в output1.txt)" << endl;
}

// =========================================================================
// ЗАДАНИЕ 2: >= 3 гласных (обратный алфавит) vs удаление гласных и дубль согласных
// =========================================================================

// Считает количество гласных букв в слове
int countVowels(string w) {
    int cnt = 0;
    for (int i = 0; i < w.size(); ++i)
        if (vowel(w[i])) ++cnt;
    return cnt;
}

// Удаляет из слова все гласные, а каждую согласную записывает дважды
string transformOtherWord(string w) {
    string res = "";
    for (int i = 0; i < w.size(); ++i) {
        char c = w[i];
        if (!vowel(c)) { // Если буква не гласная (значит, согласная)
            res += c;
            res += c;    // Дублируем согласную
        }
    }
    return res;
}

void task10() {
    printTitle("ЗАДАНИЕ 2. ГЛАСНЫЕ И СОГЛАСНЫЕ");

    cout << "Введите текст: ";
    string text;
    getline(cin, text); // Считываем всю введенную пользователем строку с пробелами

    string w[MAX];
    int k = getWords(text, w); // Разбиваем текст на отдельные слова

    string goodWords[MAX];  // Массив для слов с >= 3 гласными
    int gCount = 0;

    string otherWords[MAX]; // Массив для преобразованных остальных слов
    int oCount = 0;

    // Распределяем слова по двум группам
    for (int i = 0; i < k; ++i) {
        if (countVowels(w[i]) >= 3) {
            goodWords[gCount++] = w[i]; // Кладем в первую группу
        } else {
            string transformed = transformOtherWord(w[i]); // Преобразуем слово
            if (transformed != "") { // Если после удаления гласных слово не стало пустым
                otherWords[oCount++] = transformed;
            }
        }
    }

    // Сортируем слова с >= 3 гласными в порядке, обратном алфавитному (от z к a)
    for (int i = 0; i < gCount - 1; ++i)
        for (int j = i + 1; j < gCount; ++j)
            if (goodWords[i] < goodWords[j]) swapWords(goodWords[i], goodWords[j]);

    // Выводим обе группы на экран
    cout << "\nСлова с >= 3 гласными (обратный алфавит):" << endl;
    for (int i = 0; i < gCount; ++i) cout << goodWords[i] << endl;

    cout << "\nОстальные слова (без гласных, согласные продублированы):" << endl;
    for (int i = 0; i < oCount; ++i) cout << otherWords[i] << endl;
}

// =========================================================================
// ЗАДАНИЕ 3: Слова с ровно одной из 10 самых частых букв текста
// =========================================================================

// Если в слове ровно 1 раз встречается буква из топ-10, делает слово заглавным и добавляет (буква)
string markTopLetterWord(string w, const bool isTop10[26]) {
    int matchCount = 0;   // Сколько раз в слове встретились буквы из топ-10
    char foundLetter = 0; // Найденная буква из топ-10

    for (int i = 0; i < w.size(); ++i) {
        char c = lower(w[i]);
        if (letter(c) && isTop10[c - 'a']) { // Проверяем, входит ли буква в топ-10
            matchCount++;
            foundLetter = c;
        }
    }

    // Если буква из топ-10 встретилась 0 раз или >= 2 раз — возвращаем слово без изменений
    if (matchCount != 1) return w;

    // Переводим слово в верхний регистр и приписываем в скобках найденную букву
    string r = "";
    for (int i = 0; i < w.size(); ++i) r += upper(w[i]);
    r += "(";
    r += foundLetter;
    r += ")";

    return r;
}

void task11() {
    printTitle("ЗАДАНИЕ 3. ТОП-10 БУКВ ТЕКСТА");

    ifstream in("input.txt");
    if (!in.is_open()) {
        cerr << "Нет input.txt" << endl;
        return;
    }

    // 1. Первый проход по файлу: считаем частоту каждой из 26 букв во всем тексте
    int freq[26] = {0};
    char c;
    while (in.get(c)) { // Читаем файл посимвольно
        if (letter(c)) {
            freq[lower(c) - 'a']++;
        }
    }
    in.close(); // Закрываем файл после первого прохода

    // 2. Определяем 10 самых частых букв с помощью сортировки индексов
    int indices[26];
    for (int i = 0; i < 26; ++i) indices[i] = i; // Заполняем номерами букв (0..25)

    // Сортируем номера букв по убыванию их частоты в массиве freq
