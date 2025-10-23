#include <iostream>
#include <cmath>
#include <array>
using namespace std;

// Kiểu dữ liệu cho frame (ma trận 4x4)
struct Frame
{
    array<array<double, 4>, 4> T; // Ma trận thuần nhất 4x4
};

// subdountine to multiply two transofmr together.
void TMULT(const Frame &brela, const Frame &crelb, Frame &crela)
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            for (int k = 0; k < 4; k++)
            {
                crela.T[i][j] += brela.T[i][k] * crelb.T[k][j];
            }
        }
    }
}

int main()
{
    Frame crela;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            crela.T[i][j] = 0;
        }
    }

    Frame brela;
    brela.T = {{{1, 0, 0, 2},
                {0, 1, 0, 3},
                {0, 0, 1, 4},
                {0, 0, 0, 1}}};

    Frame crelb;
    crelb.T = {{{0, -1, 0, 1},
                {1, 0, 0, 0},
                {0, 0, 1, 2},
                {0, 0, 0, 1}}};

    TMULT(brela, crelb, crela);
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            cout << crela.T[i][j] << "   ";
        }
        cout << endl;
    }
    return 0;
}