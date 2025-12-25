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

#ifndef PAIRT_H_
#define PAIRT_H_

#include <iostream>


template<class T> class pair_t {
 public:
  // constructores
  pair_t(void); 
  pair_t(T, int);

  // destructor
  ~pair_t(void); 

  // getters & setters
  T get_val(void) const;
  int get_inx(void) const;
  void set(T, int);

  // E/S
  std::istream& read(std::istream& is = std::cin);
  std::ostream& write(std::ostream& os = std::cout) const;

 // atributos
 private:
  T val_;
  int inx_;
};

// métodos
template<class T> pair_t<T>::pair_t() : val_(), inx_(-1) {}

template<class T> pair_t<T>::pair_t(T val, int inx) : val_(val), inx_(inx) {}

template<class T> pair_t<T>::~pair_t() {}

template<class T> void pair_t<T>::set(T val, int inx) {
  val_ = val;
  inx_ = inx;
}

// GETTERS
// consigue el exponente del polinomio
template<class T> int pair_t<T>::get_inx() const {
  return inx_;
}

// consigue el coeficiente del polinomio
template<class T> T pair_t<T>::get_val() const {
  return val_;
}

// lee coeficiente y grado del polinomio
template<class T> std::istream& pair_t<T>::read(std::istream& is) {
  return is >> inx_ >> val_;
}

// escribe grado y coeficiente del polinomio
template<class T> std::ostream& pair_t<T>::write(std::ostream& os) const {
  return os << "(" << inx_ << ":" << val_ << ")";
}

//sobrecarga del operador de salida "<<"
template<class T> std::ostream& operator<<(std::ostream& os,
					   const pair_t<T>& p) {
  p.write(os);
  return os;
}

#endif  // PAIRT_H_
