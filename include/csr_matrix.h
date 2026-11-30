#pragma once

#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <random>
#include <algorithm>
#include <stdexcept>
#include <type_traits>

template <typename ValT = double>
class CSR_matrix {
public:
  size_t n_rows = 0; // число строк
  size_t n_cols = 0; // число столбцов
  size_t nz = 0; // число ненулевых элементов
  size_t capacity = 0; // объем памяти для хранения значений
  size_t* RowIndex = nullptr;
  size_t* Col = nullptr;
  ValT* Val = nullptr;

  CSR_matrix(size_t _m = 1, size_t _n = 1) : n_rows(_m), n_cols(_n), Col(nullptr), Val(nullptr)
  {
    RowIndex = new size_t[n_rows + 1]();
  }

  CSR_matrix(size_t _m, size_t _n, size_t _nz) : n_rows(_m), n_cols(_n), nz(_nz) 
  {
    RowIndex = new size_t[n_rows + 1] ();
    if (nz > 0) 
    {
      Col = new size_t[nz];
      Val = new ValT[nz]();
    }
    else 
    {
      Col = nullptr;
      Val = nullptr;
    }
    capacity = nz;
  }

  CSR_matrix(const CSR_matrix& copy) : n_rows(copy.n_rows), n_cols(copy.n_cols), nz(copy.nz), capacity(copy.capacity) 
  {
    RowIndex = new size_t[n_rows + 1];
    std::copy(copy.RowIndex, copy.RowIndex + n_rows + 1, RowIndex);
    if (copy.nz > 0 && copy.Col != nullptr && copy.Val != nullptr) 
    {
      Val = new ValT[nz];
      std::copy(copy.Val, copy.Val + nz, Val);
      Col = new size_t[nz];
      std::copy(copy.Col, copy.Col + nz, Col);
    }
    else 
    {
      Val = nullptr;
      Col = nullptr;
    }
  }

  CSR_matrix(CSR_matrix&& mov) : n_rows(mov.n_rows), n_cols(mov.n_cols), nz(mov.nz), capacity(mov.capacity) 
  {
    Col = mov.Col;
    RowIndex = mov.RowIndex;
    Val = mov.Val;

    mov.Col = nullptr;
    mov.RowIndex = nullptr;
    mov.Val = nullptr;
  }

  ~CSR_matrix() 
  {
    delete[] Col;
    delete[] RowIndex;
    delete[] Val;
  }

  CSR_matrix& operator=(const CSR_matrix& copy) 
  {
    if (this == &copy) {return *this;}

    if (n_rows != copy.n_rows) 
    {
      delete[] RowIndex;
      RowIndex = new size_t[copy.n_rows + 1];
    }
    std::copy(copy.RowIndex, copy.RowIndex + copy.n_rows + 1, RowIndex);
    if (capacity < copy.nz) 
    {
      delete[] Col;
      delete[] Val;

      Col = new size_t[copy.nz];
      Val = new ValT[copy.nz];
      capacity = copy.nz;
    }
    std::copy(copy.Col, copy.Col + copy.nz, Col);
    std::copy(copy.Val, copy.Val + copy.nz, Val);

    n_rows = copy.n_rows;
    n_cols = copy.n_cols;
    nz = copy.nz;

    return *this;
  }

  CSR_matrix& operator=(CSR_matrix&& mov) 
  {
    if (this == &mov) {return *this;}

    std::swap(Col, mov.Col);
    std::swap(RowIndex, mov.RowIndex);
    std::swap(Val, mov.Val);
    std::swap(n_rows, mov.n_rows);
    std::swap(n_cols, mov.n_cols);
    std::swap(nz, mov.nz);
    std::swap(capacity, mov.capacity);

    return *this;
  }
  
  // вектора cols, rows, vals содержат корректное описание матрицы в формате CSR
  void set_from_vectors(const std::vector<size_t>& cols, const std::vector<size_t>& rows, const std::vector<ValT>& vals)
  {
    size_t new_nz = cols.size();
    if (nz != new_nz) 
    {
      delete[] Col;
      delete[] Val;
      nz = new_nz;
      Col = new size_t[new_nz];
      Val = new ValT[new_nz];
    }
		if (n_rows != rows.size() - 1) 
    {
			delete[] RowIndex;
			RowIndex = new size_t[n_rows + 1];
      n_rows = rows.size() - 1;
			n_cols = std::max(*std::max_element(cols.begin(), cols.end()) + 1, n_rows);
		}
		std::copy(cols.begin(), cols.end(), Col);
		std::copy(vals.begin(), vals.end(), Val);
    std::copy(rows.begin(), rows.end(), RowIndex);
  }

  void generate_matrix(const size_t avg_degree, ValT minVal, ValT maxVal) 
  {
    size_t new_nz = n_rows * avg_degree;
    if (avg_degree > n_cols) 
    {
      throw std::invalid_argument("avg_degree cannot be greater than the number of columns");
    }

    if (nz != new_nz) 
    {
      delete[] Col;
      delete[] Val;

      nz = new_nz;
      capacity = nz;

      Col = new size_t[nz];
      Val = new ValT[nz];
    }

    std::random_device rd;
    std::mt19937 gen(rd());

    using DistT = std::conditional_t<std::is_floating_point_v<ValT>,
                  std::uniform_real_distribution<ValT>,
                  std::uniform_int_distribution<ValT>>;
    DistT val_dist(minVal, maxVal);

    std::uniform_real_distribution<double> prob_dist(0.0, 1.0);
    double p = static_cast<double>(avg_degree) / n_cols;

    size_t current_elem = 0;
    RowIndex[0] = 0;

    for (size_t i = 0; i < n_rows; ++i) 
    {
      for (size_t j = 0; j < n_cols && current_elem < nz; ++j) 
      {
        if (prob_dist(gen) < p) 
        {
          Col[current_elem] = j;
          Val[current_elem] = val_dist(gen);
          current_elem++;
        }
      }
      RowIndex[i + 1] = current_elem;
    }
    nz = RowIndex[n_rows];
    capacity = nz;
  }


  void print_coo() const 
  {
		std::cout << "row  col val\n";
		for (size_t i = 0; i < n_rows; ++i)
			for (size_t j = RowIndex[i]; j < RowIndex[i + 1]; ++j)
				std::cout << i << " " << Col[j] << " " << Val[j] << '\n';
	}


  void print_dense() const 
  {
		for (size_t i = 0; i < n_rows; ++i) 
    {
			size_t k = 0;
			for (size_t j = RowIndex[i]; j < RowIndex[i + 1]; ++j, ++k) 
      {
				while (k < Col[j]) 
        {
					std::cout << 0 << " ";
					++k;
				}
				std::cout << Val[j] << " ";
			}
			while (k < n_cols) 
      {
				std::cout << 0 << " ";
				++k;
			}
			std::cout << '\n';
		}
		std::cout << '\n';

  }
  //TODO
	// сложение матриц в формате CSR
  CSR_matrix operator+(const CSR_matrix& other) const
  {
    if (n_rows != other.n_rows || n_cols != other.n_cols) { throw std::invalid_argument("Matrix is expected to have the same dimensions"); }
    /*Считаем количество ненулевых элементов в новой матрице*/
    size_t countelems = 0;
    for (size_t i = 0; i < n_rows; i++)
    {
      size_t pos = RowIndex[i];
      size_t end = RowIndex[i+1];
      size_t otherpos = other.RowIndex[i];
      size_t otherend = other.RowIndex[i+1];
      while ( pos < end && otherpos < otherend)
      {
        if (Col[pos] < other.Col[otherpos]) { countelems++; pos++; }
        else if (Col[pos] > other.Col[otherpos] ) { countelems++; otherpos++; }
        else
        {
          if (Val[pos] + other.Val[otherpos] != 0.0)
          {
            countelems++;
          }
          pos++;
          otherpos++;
        }
      }
      /* Заполнение хвоста*/
      while (pos < end) { countelems++; pos++; } 
      while (otherpos < otherend) { countelems++; otherpos++; }
    }
    CSR_matrix res(n_rows, n_cols, countelems);
    res.RowIndex[0] = 0;
    size_t k = 0;
    /*Заполняем новую матрицу*/
    for (size_t i = 0; i < n_rows; i++)
    {
      size_t pos = RowIndex[i];
      size_t end = RowIndex[i + 1];
      size_t otherpos = other.RowIndex[i];
      size_t otherend = other.RowIndex[i + 1];
      while (pos < end && otherpos < otherend)
      {
        if (Col[pos] < other.Col[otherpos])
        { 
          res.Col[k] = Col[pos]; 
          res.Val[k] = Val[pos]; 
          k++; pos++; 
        }
        else if(Col[pos] > other.Col[otherpos]) 
        {
          res.Col[k] = other.Col[otherpos];
          res.Val[k] = other.Val[otherpos];
          k++; otherpos++;
        }
        else
        {
          if ((Val[pos] + other.Val[otherpos]) != 0.0)
          {
            res.Col[k] = Col[pos];
            res.Val[k] = Val[pos] + other.Val[otherpos];
            k++;
          }
          otherpos++; 
          pos++;  
        }
      }
      while (pos < end) 
      { 
        res.Col[k] = Col[pos];
        res.Val[k] = Val[pos];
        pos++;
        k++;
      }
      while (otherpos < otherend) 
      {
        res.Col[k] = other.Col[otherpos];
        res.Val[k] = other.Val[otherpos];
        otherpos++;
        k++;
      }
      res.RowIndex[i+1] = k;
    }
    return res;
  }
   
    
	// умножение матрицы на вектор
  std::vector<ValT> operator*(const std::vector<ValT>& x) const
  {
    if (n_cols != x.size()) { throw std::invalid_argument("dimensions of the matrix and vector do no match"); }
    std::vector<ValT> res(n_rows,0);
    for (size_t i = 0; i < n_rows; i++)
    {
      size_t index = RowIndex[i];
      ValT sum_elem = 0;
      while (index < RowIndex[i+1])
      {
        sum_elem += Val[index]*x[Col[index]]; 
        index++;
      }
      res[i] = sum_elem;
    }
    return res;
  }
	// транспонирование матрицы в формате CSR
	CSR_matrix transpose() const
  {
    CSR_matrix res(n_cols,n_rows);
    if (nz == 0) { return res; }

    std::vector<size_t> counters(n_cols,0);
    for (size_t i = 0; i < nz; i++)
    {
      if (Col[i] >= n_cols) { throw std::out_of_range("Column index is too big"); }
      counters[Col[i]]+=1;
    }
    size_t sum_elems = 0;
    std::vector<size_t> trow(n_cols+1,0);
    for (size_t i = 0; i < n_cols; i++)
    {
      sum_elems += counters[i];
      trow[i+1] = sum_elems;
    }
    std::vector<ValT> tval(nz,0);
    std::vector<size_t> tcol(nz,0);
    std::fill(counters.begin(), counters.end(), 0);
    for (size_t r = 0; r < n_rows; r++)
    {
      for (size_t i = RowIndex[r]; i < RowIndex[r+1]; i++)
      {
        tval[trow[Col[i]] + counters[Col[i]]] = Val[i];
        tcol[trow[Col[i]] + counters[Col[i]]] = r;
        counters[Col[i]]++; 
      }
    }
    res.set_from_vectors(tcol, trow, tval);
    return res;
  }
	// конвертер из координатного формата в формат CSR (подразумевается, что массивы приходят отсортированными)
	CSR_matrix from_coo(size_t n_rows, size_t n_cols, const std::vector<size_t>& rows, const std::vector<size_t>& cols, const std::vector<ValT>& vals)
  {
    if (rows.size() != cols.size() || rows.size() != vals.size()) { throw std::invalid_argument("Sizes of the provided arrays do not match"); }
    if (rows.size() > n_rows*n_cols) { throw std::invalid_argument("There are more elements in the arrays than in the matrix itself"); }
    CSR_matrix m(n_rows, n_cols);
    std::vector<size_t> row_index(n_rows+1,0);
    std::vector<size_t> row_counters(n_rows, 0);
    for (size_t i = 0; i < rows.size(); i++)
    {
      if (rows[i] >= n_rows || cols[i] >= n_cols) { throw std::out_of_range("Values in the rows or cols arrays are incorrect"); }
      row_counters[rows[i]] += 1;
    }
    size_t sum_elems = 0;
    for (size_t i = 0; i < n_rows; i++)
    {
      sum_elems += row_counters[i];
      row_index[i+1] = sum_elems;
    }
    m.set_from_vectors(cols, row_index, vals);
    return m;
  }
	
	// подумайте, как реализовать корректно для разных типов данных ValT
  bool operator==(const CSR_matrix& other) const
  {
    if (n_rows != other.n_rows) { return false; }
    if (n_cols != other.n_cols) { return false; }
    if (nz != other.nz) { return false; }
    for (size_t i = 0; i < n_rows + 1; i++) //строки
    {
      if (RowIndex[i] != other.RowIndex[i]) { return false; }  
    }
    for (size_t i = 0; i < nz; i++) //столбцы
    {
      if (Col[i] != other.Col[i]) { return false; }
    }
    if constexpr (std::is_floating_point_v<ValT>) //если с плавающей точкой
    {
      constexpr ValT eps = static_cast<ValT>(1e-9);
      for (size_t i = 0; i < nz; i++)
      {
        if (std::abs(Val[i] - other.Val[i]) > eps) { return false; }
      }
    }
    else 
    {
      for (size_t i = 0; i < nz; i++)
      {
        if (Val[i] != other.Val[i])  { return false; }
      }
    }
    return true;
  }
};


