// AUTOR: Sebastián Laya González
// FECHA: 08/05/23
// EMAIL: alu0101563985@edu.ull.es
// VERSION: 1.0
// ASIGNATURA: Algoritmos y Estructuras de Datos
// PRÁCTICA Nº: 6
// COMENTARIOS: se indican entre [] las pautas de estilo aplicadas de
//              "C++ Programming Style Guidelines"
//              https://geosoft.no/development/cppstyle.html

#pragma once

#include <iostream>
#include <cassert>

using namespace std;

namespace AED
{
template<class T>
class vector_t
{
public:
  vector_t(const int = 0);
  vector_t(const vector_t&); // constructor de copia
  vector_t<T>& operator=(const vector_t<T>&); // operador de asignación
  ~vector_t();
  
  void resize(const int);
  
  // getters
  T get_val(const int) const;
  int get_size(void) const;
  
  // setters
  void set_val(const int, const T);
  
  // getters-setters
  T& at(const int);
  T& operator[](const int);
  
  // getters constantes
  const T& at(const int) const;
  const T& operator[](const int) const;
  
  void write(ostream& = cout) const;
  void read(istream& = cin);

private:
  T *v_;
  int sz_;
  
  void build(void);
  void destroy(void);
};



template<class T>
vector_t<T>::vector_t(const int n):
v_(NULL),
sz_(n)
{
  build();
}



// constructor de copia
template<class T>
vector_t<T>::vector_t(const vector_t<T>& w)
{
  *this = w;
}



// operador de asignación
template<class T>
vector_t<T>&
vector_t<T>::operator=(const vector_t<T>& w)
{
  resize(w.get_size());
  for (int i = 0; i < get_size(); ++i)
    at(i) = w.at(i);
  
  return *this;
}


// destructor
template<class T>
vector_t<T>::~vector_t()
{
  destroy();
}


// constructor
template<class T>
void
vector_t<T>::build()
{
  v_ = NULL;
  if (sz_ != 0) {
    v_ = new T[sz_];
    assert(v_ != NULL);
  }
}


// destructor
template<class T>
void
vector_t<T>::destroy()
{
  if (v_ != NULL) {
    delete[] v_;
    v_ = NULL;
  }
  sz_ = 0;
}


// redimensiona lo que le pasen
template<class T>
void
vector_t<T>::resize(const int n)
{
  destroy();
  sz_ = n;
  build();
}


// GETTERS
// devuelve un elemento del vector
template<class T>
inline T
vector_t<T>::get_val(const int i) const
{
  assert(i >= 0 && i < get_size());
  return v_[i];
}


// devuelve el tamaño
template<class T>
inline int
vector_t<T>::get_size() const
{
  return sz_;
}


// SETTERS
// escribe el valor en una posición específica
template<class T>
void
vector_t<T>::set_val(const int i, const T d)
{
  assert(i >= 0 && i < get_size());
  v_[i] = d;
}


// devuelve un valor
template<class T>
T&
vector_t<T>::at(const int i)
{
  assert(i >= 0 && i < get_size());
  return v_[i];
}


// sobrecarga del operador []
template<class T>
T&
vector_t<T>::operator[](const int i)
{
  return at(i);
}


// devuelve un valor de una posición específica
template<class T>
const T&
vector_t<T>::at(const int i) const
{
  assert(i >= 0 && i < get_size());
  return v_[i];
}


// sobrecarga del operdaor []
template<class T>
const T&
vector_t<T>::operator[](const int i) const
{
  return at(i);
}


// método de escritura
template<class T>
void
vector_t<T>::write(ostream& os) const
{ 
  os << get_size() << ": [ ";
  for (int i = 0; i < get_size(); i++)
    os << at(i) << (i != get_size() - 1 ? "\t" : "");
  os << " ]" << endl;
}


// método de lectura
template<class T>
void
vector_t<T>::read(istream& is)
{
  is >> sz_;
  resize(sz_);
  for (int i = 0; i < sz_; ++i)
    is >> at(i);
}


// sobrecarga del operador <<
template<class T>
ostream&
operator<<(ostream& os, const vector_t<T>& v)
{
  v.write(os);
  return os;
}


// sobrecarga del operador >>
template<class T>
istream&
operator>>(istream& is, vector_t<T>& v)
{
  v.read(is);
  return is;
}

} // namespace