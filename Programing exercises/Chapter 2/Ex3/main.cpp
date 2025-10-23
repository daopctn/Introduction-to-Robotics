#include <iostream>
#include <cmath>
#include <array>

using namespace std;

// Kiểu dữ liệu cho frame (ma trận 4x4)
struct Frame
{
    array<array<double, 4>, 4> T; // Ma trận thuần nhất 4x4
};

// invert translation matrix
void TINVERT(const Frame &brela, Frame &arelb)
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            arelb.T[i][j] = 0;
        }
    }
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            arelb.T[i][j] = brela.T[j][i];
        }
    }
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            arelb.T[i][3] -= brela.T[j][3] * arelb.T[i][j];
        }
    }
    arelb.T[3][0] = 0;
    arelb.T[3][1] = 0;
    arelb.T[3][2] = 0;
    arelb.T[3][3] = 1;
}

// Hàm kiểm thử
int main()
{
    Frame A;
    // Ví dụ ma trận đồng nhất
    A.T = {{{1, 0, 0, 1},
            {0, 1, 0, 2},
            {0, 0, 1, 3},
            {0, 0, 0, 1}}};

    Frame Ainv;
    TINVERT(A, Ainv);
    cout << "Original:\n";
    for (auto &row : A.T)
    {
        for (auto x : row)
            cout << x << " ";
        cout << "\n";
    }

    cout << "\nInverse:\n";
    for (auto &row : Ainv.T)
    {
        for (auto x : row)
            cout << x << " ";
        cout << "\n";
    }

    return 0;
}
