#include <QTextStream>

void replaceValue(int *value, int replacement)
{
    if (value) *value = replacement;
}

void redirect(int *&pointer, int &target)
{
    pointer = &target;
}

int main()
{
    int original = 25;
    int second = 7;
    int *pointer = &original;
    replaceValue(pointer, 10);
    QTextStream out(stdout);
    out << "Адрес: " << static_cast<const void *>(pointer) << ", значение: " << *pointer << Qt::endl;
    redirect(pointer, second);
    replaceValue(pointer, 42);
    out << "Первая переменная: " << original << ", вторая: " << second << Qt::endl;
    return original == 10 && second == 42 && pointer == &second ? 0 : 1;
}
