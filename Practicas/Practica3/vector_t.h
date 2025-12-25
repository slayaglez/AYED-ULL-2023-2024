/**
  * AUTOR: Sebastián Laya González
  * FECHA: 18 MAR 2023
  * EMAIL: alu0101563985@ull.edu.es
  * VERSION: 1.2
  * ASIGNATURA: Algoritmos y Estructuras de Datos
  * PRACTICA: 2
  * COMENTARIOS: Se aplica la guía de estilo de Google
  **/
// COMPILACIÓN: g++ -g rational_t.cpp main_p2.cpp -o main_p2

#ifndef VECTORT_H_
#define VECTORT_H_

#include <iostream>
#include <cassert>

template<class T> class vector_t {
 public:
  // constructores
  vector_t(const int = 0);
  vector_t(const vector_t&); // constructor de copia

  // operador de asignación
  vector_t<T>& operator=(const vector_t<T>&);

  // destructor
  ~vector_t();
  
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

  // Redimensionado
  void resize(const int);
  
  // E/S
  void read(std::istream& = std::cin);
  void write(std::ostream& = std::cout) const;

 private:
  T *v_;
  int sz_;
  
  void build(void);
  void destroy(void);
};

// constructor
template<class T> vector_t<T>::vector_t(const int n) : v_(NULL), sz_(n) {
  build();
}

// constructor de copia
template<class T> vector_t<T>::vector_t(const vector_t<T>& w)
    : v_(NULL), sz_(0) {
  *this = w; // se invoca directamente al operator=
}

// operador de asignación 
template<class T> vector_t<T>& vector_t<T>::operator=(const vector_t<T>& w) {
  resize(w.get_size());
  for (int i = 0; i < get_size(); i++)
    at(i) = w.at(i);
  
  return *this;
}

// destructor
template<class T> vector_t<T>::~vector_t() {
  destroy();
}

// constuctor del vector
template<class T> void vector_t<T>::build() {
  v_ = NULL;
  if (sz_ != 0) {
    v_ = new T[sz_];
    assert(v_ != NULL);
  }
}

// destructor del vector
template<class T> void vector_t<T>::destroy() {
  if (v_ != NULL) {
    delete[] v_;
    v_ = NULL;
  }
  sz_ = 0;
}

// ajustar tamaño del vector
template<class T> void vector_t<T>::resize(const int n) {
  destroy();
  sz_ = n;
  build();
}

// consigue el valor de una posición específica del vector
template<class T> inline T vector_t<T>::get_val(const int i) const {
  assert(i >= 0 && i < get_size());
  return v_[i];
}

// devuelve el tamaño del vector
template<class T> inline int vector_t<T>::get_size() const {
  return sz_;
}

// cambia el valor de una posición específica del vector
template<class T> void vector_t<T>::set_val(const int i, const T d) {
  assert(i >= 0 && i < get_size());
  v_[i] = d;
}

// para acceder a una posición específica del vector
template<class T> T& vector_t<T>::at(const int i) {
  assert(i >= 0 && i < get_size());
  return v_[i];
}

// sobrecarga del operador "[]"
// para acceder a una posición del vector
template<class T> T& vector_t<T>::operator[](const int i) {
  return at(i);
}

template<class T> const T& vector_t<T>::at(const int i) const {
  //assert(i >= 0 && i < get_size());
  return v_[i];
}

// sobrecarga del operador "[]"
// para acceder a una posición del vector
template<class T> const T& vector_t<T>::operator[](const int i) const {
  return at(i);
}

// para leer el archivo de entrada
template<class T> void vector_t<T>::read(std::istream& is) {
  is >> sz_;
  resize(sz_);
  for (int i = 0; i < sz_; i++)
    is >> at(i);
}

// para escribir el vector
template<class T> void vector_t<T>::write(std::ostream& os) const {
  os << get_size() << ": [ ";
  for (int i = 0; i < get_size(); i++)
    os << at(i) << (i != get_size() - 1 ? "\t" : "");
  os << " ]" << std::endl;
}

// sobrecarga del operador de entrada ">>"
template<class T> std::istream& operator>>(std::istream& is, vector_t<T>& v) {
  v.read(is);
  return is;
}

// sobrecarga del operador de salida "<<"
template<class T> std::ostream& operator<<(std::ostream& os,
					   const vector_t<T>& v) {
  v.write(os);
  return os;
}

#endif  // VECTORT_H_
