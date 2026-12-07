#include <QTextStream>

int sum(int first, int second = 0)
{
    return first + second;
}

int square(int value)
{
    return value * value;
}

void squareInPlace(int &value)
{
    value = square(value);
}

int main()
{
    int value = 5;
    const int copy = square(value);
    const int original = value;
    squareInPlace(value);
    QTextStream(stdout) << "sum(5, 7) = " << sum(5, 7) << "\n"
        << "Квадрат копии: " << copy << ", исходное: " << original << "\n"
        << "После передачи по ссылке: " << value << Qt::endl;
    return sum(5, 7) == 12 && sum(5) == 5 && original == 5 && value == 25 ? 0 : 1;
}
