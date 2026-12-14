#include "Matrix.h"
#include<iostream>
#include<sstream>

/*
 * Консольный ввод одной матрицы: сначала вводятся размеры n и m, затем
 * элементы построчно. Матрица должна быть квадратной (n == m).
 * Возвращает 1 при успехе, 0 при неверном размере.
 */
bool console_input_matrix(Matrix<int> &a){
    size_t n,m;
    std::cin>>n>>m;
    if(n!=m){
        std::cout<<"Invalid size\n";
        return 0;
    }
    a.new_data(n,m);   // выделяем память под матрицу заданного размера
    for (size_t i = 0; i < n; i++){
        for (size_t j = 0; j < m; j++) std::cin>>a[i][j];
    }
    return 1;
}

/*
 * Индивидуальное задание, вариант 20:
 * рассчитать и вывести на экран количество элементов матрицы C, которые
 * превышают среднее арифметическое соответствующих столбцов как матрицы A,
 * так и матрицы B.
 * Алгоритм:
 *   1) вычисляется среднее арифметическое каждого столбца A и B;
 *   2) для каждого элемента C[i][j] проверяется, что он больше среднего
 *      j-го столбца и A, и B; если да - счётчик увеличивается.
 * Все три матрицы должны иметь одинаковый размер.
 */
void IDZ_20(Matrix<int> &A,Matrix<int> &B,Matrix<int> &C){
    // Проверка совпадения размеров всех трёх матриц
    if (A.return_coll() != C.return_coll() || B.return_coll() != C.return_coll() || A.return_coll() != B.return_coll() || A.return_rows()!=B.return_rows() || A.return_rows() != C.return_rows() || C.return_rows() != B.return_rows())
    {
        std::cout<<"Invalid matrix size\n";
        return;
    }
    
    // coll_A[i], coll_B[i] - средние арифметические i-х столбцов матриц A и B
    // (long double, т.к. среднее может быть дробным)
    std::vector<long double> coll_A(A.return_coll());
    std::vector<long double> coll_B(B.return_coll());
    // Среднее по столбцам A: сумма элементов столбца / число строк
    for (size_t i = 0; i < A.return_coll(); i++) {
        long double s = 0;
        for (size_t j = 0; j < A.return_rows(); j++) s += A[j][i];
        coll_A[i] = s / A.return_rows();
    }

    // То же самое для матрицы B
    for (size_t i = 0; i < B.return_coll(); i++) {
        long double s = 0;
        for (size_t j = 0; j < B.return_rows(); j++) s += B[j][i];
        coll_B[i] = s / B.return_rows();
    }

    // Подсчёт элементов C, превышающих средние обоих столбцов (j-й столбец)
    size_t cnt = 0;
    for (size_t i = 0; i < C.return_rows(); i++) {
        for (size_t j = 0; j < C.return_coll(); j++) {
            if (coll_A[j] < C[i][j] && coll_B[j] < C[i][j]) cnt++;
        }
    }
    std::cout<<"Result: " << cnt << '\n';
}

/*
 * Главная функция. Реализует систему меню:
 * главное меню (ввод из файла/консоли, запись в файл, вывод матрицы,
 * переход в подменю) и подменю (редактирование элемента, определитель,
 * результат индивидуального задания). Программа работает в бесконечном
 * цикле, пока пользователь не введёт 0 в главном меню.
 */
int main(){
    std::string test1_A = "tests_/test1/A.txt";
    std::string test2_A = "tests_/test2/A.txt";
    std::string test3_A = "tests_/test3/A.txt";
    std::string test4_A = "tests_/test4/A.txt";
    std::string test4_B = "tests_/test4/B.txt";
    std::string test4_C = "tests_/test4/C.txt";
    std::string test5_A = "tests_/test5/A.txt";
    std::string test6_A = "tests_/test6/A.txt";
    std::string pathA = "matrices/A.txt";
    std::string pathB = "matrices/B.txt";
    std::string pathC = "matrices/C.txt";
    std::string pathA_out = "matrices/A_out.txt";
    std::string pathB_out = "matrices/B_out.txt";
    std::string pathC_out = "matrices/C_out.txt";
    size_t menu_commands;   // выбранный пункт главного меню
    Matrix<int>A;           // три квадратные матрицы задания
    Matrix<int>B;
    Matrix<int>C;
    while (1)
    {
        std::cout<<"Chose command: (0)exit (1)input data from file (2)input data from console (3)overwrite data to file (4) Print matrix Y (5) option menu\n";
        std::cin>>menu_commands;
        if(menu_commands == 0) break;   // выход из программы

        // Пункт 1: чтение матриц A, B, C из файлов. Размер каждой матрицы
        // определяется автоматически. При ошибке - сообщение и возврат в меню
        if (menu_commands == 1)
        {
            int a = A.input_from_file(test6_A);
            int b = B.input_from_file(test4_B);
            int c = C.input_from_file(test4_C);
            if (!(a && b && c)){
                std::cout<<"Invalid input from file\n";
                continue;
            }
            
        }

        // Пункт 2: ввод матриц A, B, C с консоли (размер и элементы).
        // Если любая из матриц введена с неверным размером, возврат в меню
        if (menu_commands == 2)
        {
            bool f = 1;   // 1, пока все матрицы введены успешно
            std::cout<<"Write matrix A size: ";    
            f = f && console_input_matrix(A);
            std::cout<<"Write matrix B size: ";  
            f = f && console_input_matrix(B);
            std::cout<<"Write matrix С size: ";
            f = f && console_input_matrix(C);
            if(!f) continue;
        }
        
        // Пункт 3: запись матриц, находящихся в памяти, в файлы.
        // Записываются только загруженные (непустые) матрицы
        if (menu_commands == 3)
        {
            if (A.matrix!= nullptr) A.write_to_file(pathA_out);
            if (B.matrix!= nullptr) B.write_to_file(pathB_out);
            if (C.matrix!= nullptr) C.write_to_file(pathC_out);
        }

        // Пункт 4: вывод выбранной матрицы в консоль
        if (menu_commands == 4)
        {
            char c;
            std::cout<<"Chose matrix(A,B,C):\n";
            std::cin>>c;
            if (c == 'A') A.print();
            else if (c == 'B') B.print();
            else if (c == 'C') C.print();
            else std::cout << "Error: Matrix '" << c << "' does not exist.\n";
        }

        // Пункт 5: подменю работы с загруженными матрицами
        if (menu_commands == 5)
        {
            size_t option_commands;   // выбранный пункт подменю
            while(1){
                // Подменю доступно только если все три матрицы уже загружены
                if (A.matrix == nullptr || B.matrix == nullptr || C.matrix == nullptr)
                {
                    if (A.matrix == nullptr) std::cout<<"Please enter a matrix A\n";
                    if (B.matrix == nullptr) std::cout<<"Please enter a matrix B\n";
                    if (C.matrix == nullptr) std::cout<<"Please enter a matrix C\n";
                    break;
                    
                }
                
                std::cout<<"Select an option: (0)exit from option (1)Modify the values of matrix Y (2)Calculate the determinant of Y (3)Display database processing results\n";
                std::cin>>option_commands;
                if (option_commands == 0) break;   // возврат в главное меню

                // Подменю, пункт 1: интерактивное редактирование элемента.
                // Формат ввода: Y[i][j]=f, где Y - имя матрицы (A, B или C),
                // i, j - индексы (с нуля), f - новое значение
                if (option_commands == 1)
                {
                    std::string parse_matrix;
                    std::cout<<"Select the matrix and element to modify (format: Y[i][j]=f):";
                    std::getline(std::cin>>std::ws,parse_matrix);
                    // Удаляем все пробелы из введённой строки
                    parse_matrix.erase(std::remove_if(parse_matrix.begin(), parse_matrix.end(), [](unsigned char c) {return std::isspace(c);}), parse_matrix.end());
                    // Разбор строки по разделителям: имя '[' i ']' '[' j ']' '=' f
                    std::stringstream ss(parse_matrix);
                    std::string matrix_name, i_str, j_str, f_str;
                    if (getline(ss,matrix_name,'[') && getline(ss,i_str,']') && ss.get()=='[' &&getline(ss,j_str,']') && ss.get()=='=' && getline(ss,f_str))
                    {
                        try {
                            // Преобразование строк в числа; pos1..pos3 - сколько символов
                            // разобрано (чтобы отсечь ввод вида "5abc")
                            size_t pos1, pos2, pos3;
                            int i = std::stoi(i_str, &pos1);
                            int j = std::stoi(j_str, &pos2);
                            int f = std::stoi(f_str, &pos3);
                            if(i<0 || j<0){
                                std::cout<<"Invalid index: index<0\n";
                                continue;
                            }
                            // Строка должна быть разобрана целиком
                            if (pos1 == i_str.size() && pos2 == j_str.size() && pos3 == f_str.size()) 
                            {
                                // Выбор матрицы по имени, проверка выхода индексов
                                // за границы и запись нового значения
                                if (matrix_name == "A"){ 
                                    if(A.return_rows()<=(size_t)i || A.return_coll()<= (size_t)j){
                                        std::cout<<"Index out of range\n";
                                    } else A[i][j] = f;
                                }
                                else if (matrix_name == "B"){
                                    if(B.return_rows()<=(size_t)i || B.return_coll()<=(size_t)j){
                                        std::cout<<"Index out of range\n";
                                    } else B[i][j] = f;
                                }
                                else if (matrix_name == "C"){
                                    if(C.return_rows()<=(size_t)i || C.return_coll()<=(size_t)j){
                                        std::cout<<"Index out of range\n";
                                    } else C[i][j] = f;
                                }
                                else std::cout << "Error: Matrix '" << matrix_name << "' does not exist.\n";
                                
                            } else {
                                std::cout << "Error: invalid number format.\n";
                            }
                            } 
                        // stoi выбрасывает исключение, если это не число или оно слишком велико
                        catch (const std::exception&) {std::cout << "Error: numbers out of range or invalid.\n";}
                    }else std::cout << "Error: invalid format. Expected Y[i][j]=f.\n";
            }

            // Подменю, пункт 2: определитель выбранной матрицы
            // (метод Гаусса, см. Matrix::det)
            if (option_commands == 2)
            {
                char c;
                std::cout<<"Chose matrix(A,B,C):\n";
                std::cin>>c;
                if (c == 'A') A.print_det();
                else if (c == 'B') B.print_det();
                else if (c == 'C') C.print_det();
                else std::cout << "Error: Matrix '" << c << "' does not exist.\n";
            }

            // Подменю, пункт 3: обработка базы данных по индивидуальному заданию
            if (option_commands == 3) IDZ_20(A,B,C);
            
        }
        }   
    }
    return 0;
}