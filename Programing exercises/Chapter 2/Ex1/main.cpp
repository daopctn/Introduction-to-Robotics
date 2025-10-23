#include <iostream>
#include <cmath>
#include <array>

//using

using namespace std;

// Kiểu dữ liệu cho vector 3 phần tử: (x, y, θ)
struct Vec3
{
    double x;
    double y;
    double theta;
};

// Kiểu dữ liệu cho frame (ma trận 3x3)
struct Frame
{
    array<array<double, 3>, 3> T; // Ma trận thuần nhất 3x3
};

// Chuyển từ User form (x, y, θ) sang Internal form (ma trận 3x3)
void UTOI(const Vec3 &uform, Frame &iform)
{
    double c = cos(uform.theta);
    double s = sin(uform.theta);

    // Gán ma trận quay và vector vị trí
    iform.T = {{{c, -s, uform.x},
                {s, c, uform.y},
                {0, 0, 1}}};
}

// Chuyển từ Internal form (ma trận 3x3) sang User form (x, y, θ)
void ITOU(const Frame &iform, Vec3 &uform)
{
    uform.x = iform.T[0][2];
    uform.y = iform.T[1][2];
    uform.theta = atan2(iform.T[1][0], iform.T[0][0]); // Lấy góc quay từ ma trận
}

// Hàm kiểm thử
int main()
{
    Vec3 userForm = {2.0, 3.0, M_PI / 4}; // (x, y, θ = 45°)
    Frame internalForm;

    // Chuyển sang ma trận nội bộ
    UTOI(userForm, internalForm);

    cout << "Internal form (3x3 matrix):\n";
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
            cout << internalForm.T[i][j] << "\t";
        cout << endl;
    }

    // Chuyển ngược lại
    Vec3 recovered;
    ITOU(internalForm, recovered);

    cout << "\nRecovered User form:\n";
    cout << "x = " << recovered.x << ", y = " << recovered.y
         << ", θ = " << recovered.theta << " rad" << endl;

    return 0;
}
