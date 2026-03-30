#ifndef SRC_HPP
#define SRC_HPP

#include "fraction.hpp"

class matrix
{
private:
    // m行n列的矩阵，用动态二维数组存储，每个元素是分数类实例
    int m, n;
    fraction **data;

    //****************************
    // TODO: 你可以在此添加任何需要的类成员和函数。
    //****************************

public:
    //****************************
    // TODO: 你可以在此添加任何需要的类成员和函数。
    //****************************

    // 默认构造函数
    matrix()
    {
        m = n = 0;
        data = nullptr;
    }

    // TODO: 构造函数，构建 m_*n_ 的矩阵，矩阵元素设为0。
    matrix(int m_, int n_) : m(m_), n(n_)
    {
        data = new fraction *[m];
        for (int i = 0; i < m; ++i)
        {
            data[i] = new fraction[n];
            for (int j = 0; j < n; ++j)
            {
                data[i][j] = fraction(0);
            }
        }
    }

    // TODO: 拷贝构造函数，构建与 obj 完全相同的矩阵。
    matrix(const matrix &obj) : m(obj.m), n(obj.n)
    {
        data = new fraction *[m];
        for (int i = 0; i < m; ++i)
        {
            data[i] = new fraction[n];
            for (int j = 0; j < n; ++j)
            {
                data[i][j] = obj.data[i][j];
            }
        }
    }

    // TODO: 移动拷贝构造函数。
    matrix(matrix &&obj) noexcept
    {
        m = obj.m;
        n = obj.n;
        data = obj.data;
        obj.m = obj.n = 0;
        obj.data = nullptr;
    }

    // TODO: 析构函数。
    ~matrix()
    {
        for (int i = 0; i < m; ++i)
        {
            delete[] data[i];
        }
        delete[] data;
    }

    // TODO: 重载赋值号。
    matrix &operator=(const matrix &obj)
    {
        if (this == &obj)
        {
            return *this;
        }
        for (int i = 0; i < m; ++i)
        {
            delete[] data[i];
        }
        delete[] data;
        m = obj.m;
        n = obj.n;
        data = new fraction *[m];
        for (int i = 0; i < m; ++i)
        {
            data[i] = new fraction[n];
            for (int j = 0; j < n; ++j)
            {
                data[i][j] = obj.data[i][j];
            }
        }
        return *this;
    }

    // TODO: 重载括号，返回矩阵的第i行(1-based)、第j列(0-based)的元素的引用。如果 i、j 不合法，抛出 matrix_error 错误。
    fraction &operator()(int i, int j)
    {
        if (i < 1 || i > m || j < 0 || j >= n)
        {
            throw matrix_error();
        }
        return data[i - 1][j];
    }

    // TODO: 重载乘号，返回矩阵乘法 lhs * rhs 的结果。如果 lhs 的列数与 rhs 的行数不相等，抛出 matrix_error 错误。
    friend matrix operator*(const matrix &lhs, const matrix &rhs)
    {
        if (lhs.n != rhs.m)
        {
            throw matrix_error();
        }
        matrix result(lhs.m, rhs.n);
        for (int i = 0; i < lhs.m; ++i)
        {
            for (int j = 0; j < rhs.n; ++j)
            {
                result.data[i][j] = fraction(0);
                for (int k = 0; k < lhs.n; ++k)
                {
                    result.data[i][j] = result.data[i][j] + lhs.data[i][k] * rhs.data[k][j];
                }
            }
        }
        return result;
    }

    // TODO: 返回矩阵的转置。若矩阵为空，抛出 matrix_error 错误。
    matrix transposition()
    {
        if (m == 0 || n == 0)
        {
            throw matrix_error();
        }
        matrix result(n, m);
        for (int i = 0; i < m; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                result.data[j][i] = data[i][j];
            }
        }
        return result;
    }

    // TODO: 返回矩阵的行列式。建议用高斯消元实现。若矩阵不是方阵或为空，抛出 matrix_error 错误。
    fraction determination()
    {
        if (m == 0 || n == 0 || m != n)
        {
            throw matrix_error();
        }
        if (m == 1)
        {
            return data[0][0];
        }
        bool is_zero = true;
        int first_non_zero = 0;
        for (int i = 0; i < m; ++i)
        {
            if (!(data[i][0] == fraction(0)))
            {
                is_zero = false;
                first_non_zero = i;
                break;
            }
        }
        if (is_zero)
        {
            return fraction(0);
        }
        int sign = (first_non_zero == 0) ? 1 : -1;
        matrix tmp(*this);
        for (int j = 0; j < n; ++j)
        {
            tmp(1, j) = data[first_non_zero][j];
            tmp(first_non_zero + 1, j) = data[0][j];
        }
        for (int i = 2; i <= m; ++i)
        {
            fraction factor = tmp(i, 0) / tmp(1, 0);
            for (int j = 0; j < n; ++j)
            {
                tmp(i, j) = tmp(i, j) - tmp(1, j) * factor;
            }
        }
        matrix sub_matrix(m - 1, n - 1);
        for (int i = 2; i <= m; ++i)
        {
            for (int j = 2; j <= n; ++j)
            {
                sub_matrix(i - 1, j - 2) = tmp(i, j - 1);
            }
        }
        return sign * tmp(1, 0) * sub_matrix.determination();
    }
};

class resistive_network
{
private:
    // 节点数量 和 接线数量
    int interface_size, connection_size;

    // 矩阵A 和 矩阵C
    matrix adjacency, conduction;

    //****************************
    // TODO: 你可以在此添加任何需要的类成员和函数。
    //****************************

public:
    //****************************
    // TODO: 你可以在此添加任何需要的类成员和函数。
    //****************************

    // TODO: 设置电阻网络，构建矩阵A和C。节点数量为interface_size_，接线数量为connection_size_。
    //       对于 1<=i<=connection_size_，从节点from[i-1]到节点to[i-1]有接线，对应电阻为resistance[i-1]。
    //       保证接线使得电阻网络联通，from[i-1] < to[i-1]，resitance[i-1] > 0，均合法。
    resistive_network(int interface_size_, int connection_size_, int from[], int to[], fraction resistance[]) :
        interface_size(interface_size_), connection_size(connection_size_)
    {
        adjacency = matrix(connection_size_, interface_size_);
        conduction = matrix(connection_size_, connection_size_);
        for (int i = 1; i <= connection_size_; ++i)
        {
            adjacency(i, from[i - 1] - 1) = fraction(1);
            adjacency(i, to[i - 1] - 1) = fraction(-1);
            conduction(i, i - 1) = fraction(1) / resistance[i - 1];
        }
    }

    ~resistive_network() = default;

    // TODO: 返回节点 interface_id1 和 interface_id2 (1-based)之间的等效电阻。
    //       保证 interface_id1 <= interface_id2 均合法。
    fraction get_equivalent_resistance(int interface_id1, int interface_id2)
    {
        if (interface_id1 == interface_id2)
        {
            return fraction(0);
        }
        matrix ATCA = adjacency.transposition() * conduction * adjacency;
        matrix ATCA_sub_matrix_mi(interface_size - 1, interface_size - 1);
        matrix ATCA_sub_matrix_mij(interface_size - 2, interface_size - 2);
        for (int i = 1; i <= interface_size; ++i)
        {
            for (int j = 0; j < interface_size; ++j)
            {
                int real_i = (i < interface_id1) ? i : (i - 1);
                int real_j = (j < interface_id1 - 1) ? j : (j - 1);
                if (i != interface_id1 && j != interface_id1 - 1)
                    ATCA_sub_matrix_mi(real_i, real_j) = ATCA(i, j);
            }
        }
        for (int i = 1; i <= interface_size; ++i)
        {
            for (int j = 0; j < interface_size; ++j)
            {
                int real_i, real_j;
                if (i < interface_id1)
                {
                    real_i = i;
                }
                else if (i == interface_id1)
                {
                    continue;
                }
                else if (i < interface_id2)
                {
                    real_i = i - 1;
                }
                else if (i == interface_id2)
                {
                    continue;
                }
                else
                {
                    real_i = i - 2;
                }
                if (j < interface_id1 - 1)
                {
                    real_j = j;
                }
                else if (j == interface_id1 - 1)
                {
                    continue;
                }
                else if (j < interface_id2 - 1)
                {
                    real_j = j - 1;
                }
                else if (j == interface_id2 - 1)
                {
                    continue;
                }
                else
                {
                    real_j = j - 2;
                }
                ATCA_sub_matrix_mij(real_i, real_j) = ATCA(i, j);
            }
        }
        return ATCA_sub_matrix_mij.determination() / ATCA_sub_matrix_mi.determination();
    }

    // TODO: 在给定节点电流I的前提下，返回节点id(1-based)的电压。认为节点interface_size(1-based)的电压为0。
    //       对于 1<=i<=interface_size，节点i(1-based)对应电流为 current[i-1]。
    //       保证 current 使得电阻网络有解，id < interface_size 合法。
    fraction get_voltage(int id, fraction current[]) 
    {
        matrix ATCA = adjacency.transposition() * conduction * adjacency;
        matrix ATCA_sub_matrix_mn(interface_size - 1, interface_size - 1);
        for (int i = 1; i < interface_size; ++i)
        {
            for (int j = 0; j < interface_size - 1; ++j)
            {
                ATCA_sub_matrix_mn(i, j) = ATCA(i, j);
            }
        }
        for (int i = 1; i <= interface_size; ++i)
        {
            ATCA(i, id - 1) = current[i - 1];
        }
        matrix ATCA_sub_matrix_mni(interface_size - 1, interface_size - 1);
        for (int i = 1; i < interface_size; ++i)
        {
            for (int j = 0; j < interface_size - 1; ++j)
            {
                ATCA_sub_matrix_mni(i, j) = ATCA(i, j);
            }
        }
        return ATCA_sub_matrix_mni.determination() / ATCA_sub_matrix_mn.determination();
    }


    // TODO: 在给定节点电压U的前提下，返回电阻网络的功率。
    //       对于 1<=i<=interface_size，节点i(1-based)对应电压为 voltage[i-1]。
    //       保证 voltage 合法。
    fraction get_power(fraction voltage[])
    {
        matrix voltage_matrix(interface_size, 1);
        for (int i = 0; i < interface_size; ++i)
        {
            voltage_matrix(i + 1, 0) = voltage[i];
        }
        matrix uw_matrix = adjacency * voltage_matrix;
        fraction power = fraction(0);
        for (int i = 1; i <= connection_size; ++i)
        {
            power = power + conduction(i, i - 1) * uw_matrix(i, 0) * uw_matrix(i, 0);
        }
        return power;
    }
};


#endif // SRC_HPP
