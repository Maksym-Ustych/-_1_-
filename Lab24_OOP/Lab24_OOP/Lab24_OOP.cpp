#include <iostream>
#include <fstream>
#include <iomanip>
#include <clocale>
using namespace std;

class Function {
private:
    double* x;
    double* y;
    int n;

public:
    Function(int size = 0) {
        n = size;
        x = new double[n];
        y = new double[n];
    }

    ~Function() {
        delete[] x;
        delete[] y;
    }

    void setValue(int index, double xv, double yv) {
        if (index >= 0 && index < n) {
            x[index] = xv;
            y[index] = yv;
        }
    }

    friend ostream& operator<<(ostream& out, const Function& f);
    friend void findMinMax(const Function& f);

    void drawGraph() const {
        cout << "\nГрафік функції:\n";
        for (int i = 0; i < n; i++) {
            cout << "x = " << setw(6) << x[i]
                << "  y = " << setw(6) << y[i] << "   ";

                int stars = (int)y[i];
                if (stars < 0) stars = 0;

                for (int j = 0; j < stars; j++) {
                    cout << "*";
                }
                cout << endl;
        }
    }

    void writeFormattedToFile(const char* filename) const {
        ofstream out(filename);

        if (!out) {
            cout << "Помилка створення файлу " << filename << "!" << endl;
            return;
        }

        for (int i = 0; i < n; i++) {
            out << setw(10) << fixed << setprecision(3) << showpos << x[i] << "\t"
                << setw(10) << fixed << setprecision(3) << showpos << y[i] << endl;
        }

        out.close();
    }
};

ostream& operator<<(ostream& out, const Function& f) {
    out << "Значення функції:\n";
    for (int i = 0; i < f.n; i++) {
        out << "x = " << f.x[i] << "; y = " << f.y[i] << endl;
    }
    return out;
}

void findMinMax(const Function& f) {
    double minY = f.y[0];
    double maxY = f.y[0];

    for (int i = 1; i < f.n; i++) {
        if (f.y[i] < minY) minY = f.y[i];
        if (f.y[i] > maxY) maxY = f.y[i];
    }

    cout << "\nМінімум: " << minY << endl;
    cout << "Максимум: " << maxY << endl;
}

int main() {
    setlocale(LC_ALL, "");
    system("chcp 65001 > nul");

    const int n = 5;

    Function f1(n);
    Function f2(n);

    ifstream in("C:\\Users\\Ustich\\Desktop\\студент\\3 КУРС\\ООП\\на 12.04.26\\Lab24_OOP\\x64\\Debug\\data.txt");

    if (!in) {
        cout << "Помилка відкриття файлу data.txt!" << endl;
        return 1;
    }

    double xv, y1, y2;
    for (int i = 0; i < n; i++) {
        in >> xv >> y1 >> y2;
        f1.setValue(i, xv, y1);
        f2.setValue(i, xv, y2);
    }

    in.close();

    cout << "==============================" << endl;
    cout << "Перша функція" << endl;
    cout << "==============================" << endl;
    cout << f1;
    findMinMax(f1);
    f1.drawGraph();
    f1.writeFormattedToFile("output1.txt");
    cout << "\nДані першої функції записано у файл output1.txt" << endl;

    cout << "\n\n==============================" << endl;
    cout << "Друга функція" << endl;
    cout << "==============================" << endl;
    cout << f2;
    findMinMax(f2);
    f2.drawGraph();
    f2.writeFormattedToFile("output2.txt");
    cout << "\nДані другої функції записано у файл output2.txt" << endl;

    return 0;
}