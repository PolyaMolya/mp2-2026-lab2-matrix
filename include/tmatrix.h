 // ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
//

#ifndef __TDynamicMatrix_H__
#define __TDynamicMatrix_H__

#include <iostream>
#include <cassert>

using namespace std;

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

// Динамический вектор - 
// шаблонный вектор на динамической памяти
template<typename T>
class TDynamicVector
{
protected:
  size_t sz;
  T* pMem;
public:
  TDynamicVector(size_t size = 1) : sz(size)
  {
    if (sz == 0)
      throw out_of_range("Vector size should be greater than zero");
    if (sz > MAX_VECTOR_SIZE) {
        throw out_of_range("Vector size should be lower");
    }
    pMem = new T[sz]();// {}; // У типа T д.б. констуктор по умолчанию
  }
  TDynamicVector(T* arr, size_t s) : sz(s)
  {
    assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
    pMem = new T[sz];
    std::copy(arr, arr + sz, pMem);
  }
  TDynamicVector(const TDynamicVector& v)
  {
      sz = v.sz;
      pMem = new T[sz];
      std::copy(v.pMem, v.pMem + sz, pMem);
  }
  TDynamicVector(TDynamicVector&& v) noexcept
  {
      sz = v.sz;
      pMem = v.pMem;
      v.pMem = nullptr;
  }
  ~TDynamicVector()
  {
      delete [] pMem;
  }
  TDynamicVector& operator=(const TDynamicVector& v)
  {
      if (this == &v) {
          return *this;
      }
      delete[] pMem;
      sz = v.sz;
      pMem = new T[sz];
      std::copy(v.pMem, v.pMem + sz, pMem);
      return *this;
  }
  TDynamicVector& operator=(TDynamicVector&& v) noexcept
  {
      if (this == &v) {
          return *this;
      }
      delete[] pMem;
      sz = v.sz;
      pMem = v.pMem;
      v.pMem = nullptr;
      return *this;
  }

  size_t size() const noexcept { return sz; }

  // индексация
  T& operator[](size_t ind)
  {
      return pMem[ind];
  }
  const T& operator[](size_t ind) const
  {
      return pMem[ind];
  }
  // индексация с контролем
  T& at(size_t ind)
  {
      if (ind >= sz) { throw out_of_range("Vector index should be lower than size"); }
      if (ind < 0) { throw out_of_range("Vector index should be greater than zero"); }
      return pMem[ind];
  }
  const T& at(size_t ind) const
  {
      if (ind >= sz) { throw out_of_range("Vector index should be lower than size"); }
      if (ind < 0) { throw out_of_range("Vector index should be greater than zero"); }
      return pMem[ind];
  }

  // сравнение
  bool operator==(const TDynamicVector& v) const noexcept
  {
      if (sz != v.sz) {
          return false;
      }
      for (int i = 0; i < sz; i++) {
          if (pMem[i] != v.pMem[i]) {
              return 0;
          }
      }
      return 1;
  }
  bool operator!=(const TDynamicVector& v) const noexcept
  {
      return !(*this == v);
  }

  // скалярные операции
  TDynamicVector operator+(T val)
  {
      TDynamicVector t(*this);
      for (int i = 0; i < sz;i++) {
          t[i] += val;
      }
      return t;
  }
  TDynamicVector operator-(T val)
  {
      return *this + (-val);
  }
  TDynamicVector operator*(T val)
  {
      TDynamicVector t(*this);
      for (int i = 0; i < sz;i++) {
          t[i] *= val;
      }
      return t;
  }

  // векторные операции
  TDynamicVector operator+(const TDynamicVector& v)
  {
      if (sz != v.sz) {
          throw "sizes are different";
      }
      TDynamicVector t(sz);
      for (int i = 0; i < sz;i++) {
          t[i] = v[i] + pMem[i];
      }
      return t;
  }
  TDynamicVector operator-(const TDynamicVector& v)
  {
      if (sz != v.sz) {
          throw "sizes are different";
      }
      TDynamicVector t(sz);
      for (int i = 0; i < sz;i++) {
          t[i] = pMem[i] - v[i];
      }
      return t;
  }
  T operator*(const TDynamicVector& v) noexcept(noexcept(T()))
  {
      if (sz != v.sz) {
          throw "sizes are different";
      }
      T ans{};
      for (int i = 0; i < sz; i++) {
          ans += pMem[i] * v[i];
      }
      return ans;
  }

  friend void swap(TDynamicVector& lhs, TDynamicVector& rhs) noexcept
  {
    std::swap(lhs.sz, rhs.sz);
    std::swap(lhs.pMem, rhs.pMem);
  }

  // ввод/вывод
  friend istream& operator>>(istream& istr, TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      istr >> v.pMem[i]; // требуется оператор>> для типа T
    return istr;
  }
  friend ostream& operator<<(ostream& ostr, const TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      ostr << v.pMem[i] << ' '; // требуется оператор<< для типа T
    return ostr;
  }
};


// Динамическая матрица - 
// шаблонная матрица на динамической памяти
template<typename T>
class TDynamicMatrix : private TDynamicVector<TDynamicVector<T>>
{
  using TDynamicVector<TDynamicVector<T>>::pMem;
  using TDynamicVector<TDynamicVector<T>>::sz;
public:
  TDynamicMatrix(size_t s = 1) : TDynamicVector<TDynamicVector<T>>(s)
  {
      if (s > MAX_MATRIX_SIZE) {
          throw "Matrix size should be lower";
      }
    for (size_t i = 0; i < sz; i++)
      pMem[i] = TDynamicVector<T>(sz);
  }

  using TDynamicVector<TDynamicVector<T>>::operator[];
  using TDynamicVector<TDynamicVector<T>>::at;
  using TDynamicVector<TDynamicVector<T>>::size;
  // сравнение
  bool operator==(const TDynamicMatrix& m) const noexcept
  {
      for (int i = 0; i < sz; i++) {
          if (pMem[i] != m[i]) {
              return 0;
          }
      }
      return 1;
  }
  TDynamicMatrix transpose() const {
      TDynamicMatrix x(*this);
      for (int i = 0; i < x.sz; i++) {
          for (int j = i; j < x.sz; j++) {
              std::swap(x[i][j], x[j][i]);
          }
      }
      return x;
  }
  // матрично-скалярные операции
  TDynamicMatrix operator*(const T& val)
  {
      TDynamicMatrix mat(*this);
      for (int i = 0; i < sz; i++) {
          mat.pMem[i] = mat.pMem[i] * val;
      }
      return mat;
  }

  // матрично-векторные операции
  TDynamicVector<T> operator*(const TDynamicVector<T>& v)
  {
      //исключение выбросится в векторе
      TDynamicVector<T> x(sz);
      for (int i = 0; i < sz; i++) {
          x[i] = pMem[i] * v;
      }
      return x;
  }

  // матрично-матричные операции
  TDynamicMatrix operator+(const TDynamicMatrix& m)
  {
      TDynamicMatrix x(sz);
      for (int i = 0; i < sz; i++) {
          x.pMem[i] = pMem[i] + m.pMem[i];
      }
      return x;
  }
  TDynamicMatrix operator-(const TDynamicMatrix& m)
  {
      TDynamicMatrix x(sz);
      for (int i = 0; i < sz; i++) {
          x.pMem[i] = pMem[i] - m.pMem[i];
      }
      return x;
  }
  TDynamicMatrix operator*(const TDynamicMatrix& m)
  {
      TDynamicMatrix x(sz);
      TDynamicMatrix tmp = m.transpose();
      for (int i = 0; i < sz; i++) {
          for (int j = 0; j < sz; j++) {
              x.pMem[i][j] = (*this)[i] * tmp[j];
          }
      }
      return x;
  }

  // ввод/вывод
  friend istream& operator>>(istream& istr, TDynamicMatrix& v)
  {
      for (int i = 0; i < v.sz; i++) {
          istr >> v.pMem[i];
      }
      return istr;
  }
  friend ostream& operator<<(ostream& ostr, const TDynamicMatrix& v)
  {
      for (int i = 0; i < v.sz; i++) {
          ostr << v[i] << "\n";
      }
      return ostr;
  }
};

#endif
