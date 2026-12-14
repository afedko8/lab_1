#pragma once
#include<vector>
#include<iostream>
#include<iomanip>
#include<string>
#include<algorithm>
#include<utility>
#include<fstream>
#include<cmath>
#include<cctype>
#include<type_traits>

/*
 * Класс Matrix<T> - шаблонный класс динамической матрицы.
 * Элементы хранятся в двумерном динамическом массиве T** (массив указателей
 * на строки). Размерность определяется во время работы программы.
 * Класс умеет: вводить матрицу из консоли и из файла (размер определяется
 * автоматически по содержимому файла), выводить в консоль и в файл,
 * вычислять определитель методом Гаусса.
 */
template<typename T>
class Matrix
{
private:
    size_t coll;    // количество столбцов
    size_t rows;    // количество строк
    bool is_zero;   // служебный флаг (в программе не используется)
    
public:
    T** matrix;     // сами данные: matrix[i][j] - элемент в строке i, столбце j

    // Создаёт матрицу размера n x m, заполненную нулями
    Matrix(size_t n, size_t m);

    // Создаёт матрицу и сразу загружает её из файла по пути path
    Matrix(std::string &path) : Matrix(){
        input_from_file(path);
    }

    // Освобождает память двумерного массива m, содержащего r строк
    static void free_data(T** m, size_t r);

    // Выделяет память под массив r x c, заполненный нулями, и возвращает его
    static T** alloc_data(size_t r, size_t c);

    // Оператор [] возвращает указатель на строку, поэтому запись A[i][j]
    // даёт доступ к элементу матрицы (без проверки границ)
    T* operator[](size_t index){
        return matrix[index];
    }

    // Пересоздаёт матрицу размера n x m: освобождает старые данные
    // (если они были) и выделяет новые, заполненные нулями
    void new_data(size_t n, size_t m){
        if(matrix != nullptr){
            free_data(matrix,rows);
            matrix = nullptr;
        }
        rows = n;
        coll = m;
        matrix = alloc_data(n,m);
    }

    // Геттеры: количество столбцов, строк и общее число элементов
    size_t return_coll(){ return coll;}
    size_t return_rows(){ return rows;}
    Matrix();    // конструктор по умолчанию - пустая матрица (0 x 0)
    ~Matrix();   // деструктор - освобождает память
    void print();                          // вывод матрицы в консоль
    size_t size(){return rows*coll;}
    void input();                          // ввод элементов с консоли (размер уже задан)
    bool input_from_file(std::string &path);   // чтение матрицы из файла
    void write_to_file(std::string &path);     // запись матрицы в файл

    // Ниже - вспомогательные операции над матрицами. В меню программы
    // они не используются, оставлены как расширение класса.
    void add(Matrix &b);        // сложение: this += b
    void mult(T val);           // умножение на число (объявлено, но не реализовано)
    void mult(Matrix &b);       // умножение: this = this * b
    void power(size_t p);       // возведение в степень p (быстрое возведение)
    void pad_to_square();       // дополнение нулями до квадратной матрицы

    auto det();                 // вычисление определителя
    int to_triangle();          // приведение к треугольному виду (метод Гаусса)

    // Вычисляет определитель и выводит его в консоль с двумя знаками
    // после запятой. fixed убирает экспоненциальную запись (1.23e+06).
    // Очень малые по модулю значения (погрешность метода) обнуляются,
    // чтобы не печатать "-0.00".
    void print_det(){
        long double d = det();
        if (std::abs(d) < 1e-12) d = 0;
        std::cout << "Determinant: " << std::fixed << std::setprecision(2) << d << '\n';
    }
};

// Освобождение памяти двумерного массива: сначала каждая строка, затем
// массив указателей на строки
template<typename T>
void Matrix<T>::free_data(T** m, size_t r){
    if (!m) return;
    for (size_t i = 0; i < r; i++)
    {
        delete[] m[i];
    }
    delete[] m;
}

// Выделение памяти: массив из r указателей, каждый указывает на строку
// из c элементов. Скобки () после new T[c] обнуляют элементы
template<typename T>
T** Matrix<T>::alloc_data(size_t r, size_t c){
    T** m = new T*[r];
    for (size_t i = 0; i < r; i++)
    {
        m[i] = new T[c]();
    }
    return m;
}

// Конструктор по умолчанию: пустая матрица без выделенной памяти
template<typename T>
Matrix<T>::Matrix(){
    is_zero = 1;
    rows = 0;
    coll = 0;
    matrix = nullptr;
}

// Конструктор матрицы n x m (n строк, m столбцов), заполненной нулями
template<typename T>
Matrix<T>::Matrix(size_t n, size_t m) : coll(m), rows(n), is_zero(true) {
    matrix = alloc_data(rows, coll);
}

// Деструктор: освобождает память, чтобы не было утечек
template<typename T>
Matrix<T>::~Matrix() {
    free_data(matrix, rows);
    matrix=nullptr;
}

// Вывод матрицы в консоль. Сначала находится максимальная длина записи
// числа (width), затем каждый элемент выводится в поле одинаковой ширины,
// чтобы столбцы получились ровными
template<typename T>
void Matrix<T>::print(){
    size_t width=0;
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < coll; j++)
        {
            width = std::max(width, std::to_string(matrix[i][j]).size());
        }
    }

    for (size_t i = 0; i < this->rows; i++)
    {
        for (size_t j = 0; j < this->coll; j++)
        {
            std::cout<<std::setw(width+1)<<matrix[i][j]<< ' ';
        }
        std::cout<<std::endl;
    }
}

// Построчный ввод всех элементов матрицы с консоли (размер уже задан)
template<typename T>
void Matrix<T>::input(){
    for (size_t i = 0; i < this->rows; i++)
    {
        for (size_t j = 0; j < this->coll; j++)
        {
            std::cin>>matrix[i][j];
        }
    }
}

/*
 * Чтение матрицы из файла. Размер определяется автоматически, без участия
 * пользователя. Файл читается в два прохода:
 *   1) подсчёт: для каждой непустой строки считается число "слов"
 *      (чисел, разделённых пробелами); все строки должны содержать
 *      одинаковое число чисел, иначе матрица некорректна;
 *   2) после проверки, что строк столько же, сколько столбцов (матрица
 *      квадратная), выделяется память и числа считываются в массив.
 * Возвращает 1 при успехе, 0 при любой ошибке (в этом случае сообщение
 * об ошибке выводится в cerr, и вызывающий код возвращается в меню).
 */
template<typename T>
bool Matrix<T>::input_from_file(std::string &path){
    // Если в матрице уже были данные - освобождаем их перед загрузкой новых
    if (matrix != nullptr)
    {
        free_data(matrix,rows);
        matrix = nullptr;
        rows = 0;
        coll = 0;
    }
    
    size_t row=0,col=0;           // найденное число строк и столбцов
    std::ifstream file(path);
    std::string line;
    bool flag = 0;                // признак того, что число столбцов уже запомнено
    size_t tmp_cur_coll = 0;      // число столбцов в первой строке
    if (!file.is_open()){ 
        std::cerr<<"The file did not open\n";
        return 0;
    }

    // Первый проход: определяем размеры матрицы
    while (std::getline(file, line))
    {
        if (line.empty()) continue;   // пустые строки пропускаем
        const char* start = line.data();
        const char* end = line.data()+line.size();
        size_t curr_coll = 0;         // число чисел в текущей строке
        // Разбор строки на слова: пропускаем пробелы, затем считаем слово
        while (start < end)
        {
            while (start < end && std::isspace(static_cast<unsigned char>(*start))) {
            start++;
            }
            if (start < end) {
                curr_coll++;
                while (start < end && !std::isspace(static_cast<unsigned char>(*start))) {
                    start++;
                }
            }
        }
        if (curr_coll == 0) continue;   // строка из одних пробелов
        row++;
        // Все строки должны быть одной длины
        if (tmp_cur_coll != 0 && tmp_cur_coll != curr_coll) {
            std::cerr<<"Invalid matrix\n";
            return 0;
        }
        // Запоминаем длину первой строки как эталон
        if (!flag) {
            tmp_cur_coll = curr_coll; 
            flag=1;
        }
    }

    col=tmp_cur_coll;

    if (row == 0 || col == 0) return 0;   // пустой файл
    // По заданию матрицы квадратные: число строк должно равняться числу столбцов
    if (row != col)
    {
        std::cerr<<"Invalid input: rows != colums\n";
        return 0;
    }
    
    

    // Выделяем память под найденный размер
    this->matrix = alloc_data(row,col);
    this->rows = row;
    this->coll = col;
    // Второй проход: возвращаемся в начало файла и читаем сами числа
    file.clear();
    file.seekg(0);
    for (size_t i = 0; i < row; i++)
    {
        for (size_t j = 0; j < col; j++)
        {
            // Если вместо числа встретился посторонний символ - ошибка
            if (!(file >> this->matrix[i][j])) {
                std::cerr << "Invalid element in matrix\n";
                return 0;
            }
        }
        
    }
    return 1;
}

// Запись матрицы в файл: каждая строка матрицы - отдельная строка файла,
// элементы разделены пробелом (формат совпадает с форматом чтения)
template<typename T>
void Matrix<T>::write_to_file(std::string &path){
    std::ofstream file(path);
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < coll; j++)
        {
            if (j<coll-1)
            {
                file<< matrix[i][j]<< ' ';
            }else{
                file<< matrix[i][j]<<'\n';
            }
        }
        
    }
    
}

// Сложение матриц: this += b. Размеры должны совпадать
template<typename T>
void Matrix<T>::add(Matrix &b){
    if (!((this->rows == b.rows) && (this->coll == b.coll)))
    {
        std::cout<<"Error: Matrix dimensions do not match for addition.";
        return;
    }
    for (size_t i = 0; i < this->rows; i++)
    {
        for (size_t j = 0; j < this->coll; j++)
        {
            matrix[i][j]+=b.matrix[i][j];
        }
    }
}

// Умножение матриц: this = this * b. Число столбцов this должно равняться
// числу строк b. Результат считается во временном массиве new_matrix,
// затем старые данные освобождаются и подменяются новыми
template<typename T>
void Matrix<T>::mult(Matrix &b) {
    if (this->coll != b.rows) {
        std::cout << "Error: Matrix dimensions do not match for multiplication.\n";
        return;
    }

    size_t new_coll = b.coll;
    T** new_matrix = alloc_data(this->rows, new_coll);
    for (size_t i = 0; i < this->rows; i++) {
        for (size_t j = 0; j < new_coll; j++) {
            T sum = T(0);   // скалярное произведение i-й строки на j-й столбец
            for (size_t k = 0; k < this->coll; k++) {
                if (matrix[i][k] == T(0)) continue;   // нулевые слагаемые пропускаем
                sum += matrix[i][k] * b.matrix[k][j];
            }
            new_matrix[i][j] = sum;
        }
    }

    free_data(matrix, rows);
    matrix = new_matrix;
    coll = new_coll;
}

// Дополнение матрицы нулями до квадратной (размер - максимум из rows и coll)
template<typename T>
void Matrix<T>::pad_to_square(){
    if (rows!=coll)
    {
        size_t new_size = std::max(rows,coll);
        T** new_matrix = alloc_data(new_size, new_size);
        // Копируем старые элементы в левый верхний угол новой матрицы
        for (size_t i = 0; i < rows; i++)
        {
            for (size_t j = 0; j < coll; j++)
            {
                new_matrix[i][j] = matrix[i][j];
            }
        }
        free_data(matrix, rows);
        matrix = new_matrix;
        rows = new_size;
        coll = new_size;
    }
}

// Возведение матрицы в степень p методом быстрого возведения (по двоичному
// разложению p). result - накопленный результат (изначально единичная
// матрица), base - текущая степень исходной матрицы (A, A^2, A^4, ...)
template<typename T>
void Matrix<T>::power(size_t p){
    pad_to_square();
    Matrix<T> result(rows,rows);
    for (size_t i = 0; i < rows; i++)
    {
        result.matrix[i][i] = T(1);
    }
    if (p==0){
        std::swap(matrix, result.matrix);   // A^0 = единичная матрица
        return;
    }
    if (p == 1) return;

    Matrix<T> base(rows,rows);
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < coll; j++)
        {
            base.matrix[i][j] = matrix[i][j];
        }
    }
    while (p>0)
    {
        if (p%2) result.mult(base);   // текущий бит p равен 1 - домножаем результат
        p/=2;
        if(p>0) base.mult(base);      // возводим base в квадрат
    }
    std::swap(matrix, result.matrix);
}

/*
 * Приведение матрицы к верхнетреугольному виду методом Гаусса с выбором
 * главного элемента по столбцу (частичный выбор ведущего элемента).
 * Для каждого столбца k:
 *   1) среди строк от r и ниже ищется строка p с наибольшим по модулю
 *      элементом в столбце k (это уменьшает вычислительную погрешность)33;
 *   2) если там 0, столбец пропускается;
 *   3) строки p и r меняются местами (меняются указатели, а не данные);
 *      при каждой перестановке определитель меняет знак;
 *   4) из каждой строки ниже ведущей вычитается ведущая, умноженная на
 *      коэффициент f, так что элементы под ведущим обнуляются.
 * Возвращает sign = +1 или -1 (знак от перестановок строк).
 * Матрица изменяется, поэтому для определителя используется копия.
 */
template<typename T>
int Matrix<T>::to_triangle(){
    int sign = 1;     // знак определителя от числа перестановок строк
    size_t r = 0;     // номер текущей ведущей строки
    for (size_t k = 0; k < coll && r < rows; k++)
    {
        // Поиск строки с максимальным по модулю элементом в столбце k
        size_t p = r;
        for (size_t i = r + 1; i < rows; i++)
        {
            if (std::abs(matrix[i][k]) > std::abs(matrix[p][k]))
            {
                p = i;
            }
        }
        if (matrix[p][k] == T(0)) continue;   // весь столбец ниже r нулевой

        // Перестановка строк - меняем знак определителя
        if (p != r)
        {
            std::swap(matrix[p], matrix[r]);
            sign = -sign;
        }

        // Обнуление элементов столбца k ниже ведущего
        for (size_t i = r + 1; i < rows; i++)
        {
            T f = matrix[i][k] / matrix[r][k];   // коэффициент вычитания
            for (size_t j = k; j < coll; j++)
            {
                matrix[i][j] -= f * matrix[r][j];
            }
        }
        r++;
    }
    return sign;
}

/*
 * Определитель квадратной матрицы.
 * Алгоритм: копия матрицы приводится к треугольному виду методом Гаусса,
 * после чего определитель равен произведению элементов главной диагонали,
 * умноженному на знак от перестановок строк. Если какой-либо диагональный
 * элемент равен 0, определитель равен 0.
 * Вычисления ведутся в типе long double, чтобы деление в методе Гаусса не
 * теряло дробную часть (для T = int результат был бы неверным).
 * Работает для матриц любого размера.
 */
template<typename T>
auto Matrix<T>::det(){
    using result_type = std::common_type_t<T, long double>;

    // Определитель есть только у квадратной матрицы
    if (rows != coll)
    {
        std::cerr<<"Matrix must be square to compute determinant";
        return result_type{0};
    }
    if (this->size() == 0) return result_type{1};   // определитель пустой матрицы = 1

    // Копия матрицы в вещественном типе - исходная матрица не портится
    Matrix<result_type> tmp(rows, coll);
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < coll; j++)
        {
            tmp.matrix[i][j] = static_cast<result_type>(matrix[i][j]);
        }
    }

    int sign = tmp.to_triangle();

    // Произведение диагональных элементов с учётом знака
    result_type result = result_type(sign);
    for (size_t i = 0; i < rows; i++)
    {
        if (tmp.matrix[i][i] == result_type(0)) return result_type{0};
        result *= tmp.matrix[i][i];
    }
    return result;
}