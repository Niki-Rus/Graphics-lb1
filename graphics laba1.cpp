#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <locale.h>
using namespace std;

struct Pixel {
    unsigned char r, g, b;
};

int main() {
    setlocale(LC_ALL, "Russian");
    ifstream in("input.ppm", ios::binary);
    if (!in) {
        cerr << "Не удалось открыть input.ppm\n";
        return 1;
    }

    string format;
    int width, height, maxval;
    in >> format >> width >> height >> maxval;
    in.ignore();

    vector<Pixel> data(width * height);
    in.read((char*)data.data(), data.size() * 3);
    in.close();

    data[0] = { 64, 64, 255 };                     // верхний левый угол
    data[width - 1] = { 255, 255, 64 };            // верхний правый угол
    data[(height - 1) * width] = { 255, 64, 255 }; // нижний левый угол

    //Сохраняем результат в PPM
    ofstream out("output.ppm", ios::binary);
    out << format << "\n" << width << " " << height << "\n" << maxval << "\n";
    out.write((char*)data.data(), data.size() * 3);
    out.close();

    cout << "Готово! Файл сохранён как output.ppm\n";

    //Дополнительно сохраняем PBM 
    ofstream out_pbm("output.pbm");
    out_pbm << "P1\n" << width << " " << height << "\n";
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Pixel p = data[y * width + x];
            int gray = (int)(0.3 * p.r + 0.59 * p.g + 0.11 * p.b);
            int bit = (gray > 127) ? 1 : 0; // 1 = белый, 0 = чёрный
            out_pbm << bit << " ";
        }
        out_pbm << "\n";
    }
    out_pbm.close();
    cout << "Дополнительно сохранён output.pbm (чёрно-белый PBM)\n";
    return 0;
}
