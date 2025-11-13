#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

//Matrix class using raw pointers 
//Implements addition, multiplication, diagonal sums, and utilities.
class Matrix {
private:
    int n;          //dimension of the n x n matrix
    int* data;      //raw dynamic array storing all values in row‑major order

public:
    //Default constructor
    Matrix() : n(0), data(nullptr) {}

    //Constructor that allocates an n x n matrix
    explicit Matrix(int n_) : n(n_) {
        data = new int[n * n]{}; //initialize all values to 0
    }

    //Copy constructor (deep copy)
    Matrix(const Matrix& other) : n(other.n) {
        data = new int[n * n];
        for (int i = 0; i < n * n; ++i)
            data[i] = other.data[i];
    }

    //Copy assignment operator (deep copy)
    Matrix& operator=(const Matrix& other) {
        if (this == &other) return *this; //self‑assignment check

        delete[] data; //delete existing data
        n = other.n;
        data = new int[n * n];
        for (int i = 0; i < n * n; ++i)
            data[i] = other.data[i];

        return *this;
    }

    //Destructor
    ~Matrix() {
        delete[] data;
    }

    //Returns matrix size (n)
    int size() const { return n; }

    //Access element at (row, col)
    int& at(int row, int col) {
        return data[row * n + col];
    }

    const int& at(int row, int col) const {
        return data[row * n + col];
    }

    //Read matrix values from file stream
    void read(std::istream& in) {
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                in >> at(i, j);
    }

    //Print matrix with aligned columns
    void print(std::ostream& out) const {
        int width = 0;

        //Determine the widest number for alignment
        for (int i = 0; i < n * n; ++i) {
            int val = data[i];
            int w = (val < 0 ? 2 : 1); //account for minus sign
            val = abs(val);
            while (val >= 10) {
                val /= 10;
                w++;
            }
            width = std::max(width, w);
        }
        width++; //add spacing

        //Print row by row
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j)
                out << std::setw(width) << at(i, j);
            out << '\n';
        }
    }

    //Operator overloading: Matrix addition A + B
    Matrix operator+(const Matrix& rhs) const {
        Matrix res(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                res.at(i, j) = at(i, j) + rhs.at(i, j);
        return res;
    }

    //Operator overloading: Matrix multiplication A * B
    Matrix operator*(const Matrix& rhs) const {
        Matrix res(n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                int sum = 0;
                for (int k = 0; k < n; ++k)
                    sum += at(i, k) * rhs.at(k, j);
                res.at(i, j) = sum;
            }
        }
        return res;
    }

    //Sum of main diagonal
    int mainDiagonalSum() const {
        int sum = 0;
        for (int i = 0; i < n; ++i)
            sum += at(i, i);
        return sum;
    }

    //Sum of secondary diagonal
    int secondaryDiagonalSum() const {
        int sum = 0;
        for (int i = 0; i < n; ++i)
            sum += at(i, n - 1 - i);
        return sum;
    }
};

//Swap two rows — pass matrix by VALUE so original is not changed
Matrix swapRows(Matrix m, int r1 = 0, int r2 = 1) {
    int n = m.size();
    if (r1 >= 0 && r2 >= 0 && r1 < n && r2 < n && r1 != r2) {
        for (int j = 0; j < n; ++j) {
            std::swap(m.at(r1, j), m.at(r2, j));
        }
    }
    return m;
}

//Swap two columns — also by VALUE
Matrix swapCols(Matrix m, int c1 = 0, int c2 = 1) {
    int n = m.size();
    if (c1 >= 0 && c2 >= 0 && c1 < n && c2 < n && c1 != c2) {
        for (int i = 0; i < n; ++i) {
            std::swap(m.at(i, c1), m.at(i, c2));
        }
    }
    return m;
}

//Update a single element — by VALUE
Matrix updateElement(Matrix m, int r = 0, int c = 0, int val = 100) {
    int n = m.size();
    if (r >= 0 && r < n && c >= 0 && c < n)
        m.at(r, c) = val;
    return m;
}

//MAIN DRIVER of the program
int main() {
    std::string filename;

    //Ask user for input file name
    std::cout << "Enter file name: ";
    std::cin >> filename;

    std::ifstream fin(filename);
    if (!fin) {
        std::cerr << "File not found.\n";
        return 1;
    }

    int n;
    fin >> n; //read matrix size

    Matrix A(n), B(n);

    //Load matrices from file
    A.read(fin);
    B.read(fin);

    //Display matrices A and B
    std::cout << "Matrix A:\n";
    A.print(std::cout);
    std::cout << "\nMatrix B:\n";
    B.print(std::cout);

    //Show A + B
    std::cout << "\nA + B:\n";
    (A + B).print(std::cout);

    //Show A * B
    std::cout << "\nA * B:\n";
    (A * B).print(std::cout);

    //Diagonal sums
    std::cout << "\nMain diagonal sum of A: " << A.mainDiagonalSum() << "\n";
    std::cout << "Secondary diagonal sum of A: " << A.secondaryDiagonalSum() << "\n";

    //Swap rows example
    std::cout << "\nSwap rows 0 and 1 (copy):\n";
    swapRows(A).print(std::cout);

    //Swap columns example
    std::cout << "\nSwap cols 0 and 1 (copy):\n";
    swapCols(A).print(std::cout);

    //Update element example
    std::cout << "\nUpdate element (0,0)=100 (copy):\n";
    updateElement(A).print(std::cout);

    return 0;
}

