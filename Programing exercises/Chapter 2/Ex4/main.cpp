#include <iostream>
#include <cmath>
#include <array>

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

// invert translation matrix
void TINVERT(const Frame &brela, Frame &ARELB)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            ARELB.T[i][j] = 0;
        }
    }
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            ARELB.T[i][j] = brela.T[j][i];
        }
    }
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            ARELB.T[i][2] -= brela.T[j][2] * ARELB.T[i][j];
        }
    }
    ARELB.T[2][0] = 0;
    ARELB.T[2][1] = 0;
    ARELB.T[2][2] = 1;
}

// subdountine to multiply two transofmr together.
void TMULT(const Frame &brela, const Frame &crelb, Frame &crela)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            crela.T[i][j] = 0;
        }
    }
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                crela.T[i][j] += brela.T[i][k] * crelb.T[k][j];
            }
        }
    }
}

// Hàm kiểm thử
int main()
{

    Vec3 ARELU = {11.0, -1.0, 30.0};
    Vec3 ARELB = {0.0, 7.0, 45.0};
    Vec3 URELC = {-3.0, -3.0, -30.0};

    Frame UTA;
    Frame BTA;
    Frame CTU;

    UTOI(ARELU, UTA);
    UTOI(ARELB, BTA);
    UTOI(URELC, CTU);

    Frame inverseUTA;
    Frame inverseCTU;

    TINVERT(UTA, inverseUTA);
    TINVERT(CTU, inverseCTU);

    // multiply BTA, inverseUTA, inverse CTU

    Frame temp1;
    Frame res;

    TMULT(BTA, inverseUTA, temp1);
    TMULT(temp1, inverseCTU, res);

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cout << res.T[i][j] << "  ";
        }
        cout << endl;
    }

    Vec3 vecRes;
    ITOU(res, vecRes);

    // THÊM PHẦN IN KẾT QUẢ:
    cout << "\nUser representation (x, y, theta):" << endl;
    cout << "x = " << vecRes.x << endl;
    cout << "y = " << vecRes.y << endl;
    cout << "theta = " << vecRes.theta * 180.0 / M_PI << " degrees" << endl;

    return 0;
}
