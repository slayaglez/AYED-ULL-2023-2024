// AUTOR: Sebastián Laya González
// FECHA: 24/02/2024
// EMAIL: alu0101563985@ull.edu.es
// VERSION: 1.0
// ASIGNATURA: Algoritmos y Estructuras de Datos
// PRÁCTICA Nº: 2
// COMENTARIOS: se indican entre [] las pautas de estilo aplicadas de
//              "C++ Programming Style Guidelines"
//              https://geosoft.no/development/cppstyle.html

// pauta de estilo [92]: comentarios multilínea usando solo "//"

#include "rational_t.hpp"

// Constructor
rational_t::rational_t(const int n, const int d)
{
  assert(d != 0);
  num_ = n, den_ = d;
}

// pauta de estilo [87]: 3 líneas de separación entre métodos

// pauta de estilo [83]: tipo retornado en línea anterior al método
// getter de numerador
inline
int rational_t::get_num() const
{
  return num_;
}


// getter de denominador
inline
int rational_t::get_den() const
{
  return den_;
}


// setter de numerador
void rational_t::set_num(const int n)
{
  num_ = n;
}


// setter de denominador
void rational_t::set_den(const int d)
{
  assert(d != 0);
  den_ = d;
}


// devuelve el resultado
inline
double rational_t::value() const
{ 
  return double(get_num()) / get_den();
}


// devuelve el negativo del resultado
rational_t  rational_t::opposite() const
{ 
  return rational_t((-1)*get_num(), get_den());
}


// invierte el racional
rational_t rational_t::reciprocal() const
{ 
  return rational_t(get_den(), get_num());
}



// comparaciones
bool rational_t::is_equal(const rational_t& r, const double precision) const
{ 
  return fabs(value() - r.value()) < precision;
}


// mayor que
bool rational_t::is_greater(const rational_t& r, const double precision) const
{
  return (value() - r.value()) > precision;
}


// menor que
bool rational_t::is_less(const rational_t& r, const double precision) const
{
  return r.is_greater(*this, precision);
}


// Operaciones
// suma
rational_t rational_t::add(const rational_t& r) const
{
  return rational_t(get_num() * r.get_den() + get_den() * r.get_num(), 
                    get_den() * r.get_den());
}


// resta
rational_t rational_t::substract(const rational_t& r) const
{
  return add(r.opposite());
}


// multiplicación de racionales
rational_t rational_t::multiply(const rational_t& r) const
{
  return rational_t(get_num() * r.get_num(), get_den() * r.get_den());
}


// división de racionales
rational_t rational_t::divide(const rational_t& r) const
{
  return multiply(r.reciprocal());
}


// FASE I: operadores
// Sobrecarga suma
rational_t operator+(const rational_t& a, const rational_t& b)
{
  // rellenar código
  // una suma fraccionaria se reduce a num1 * den2 + num2 * den1 / den1 * den2
  double new_num = (a.get_num() * b.get_den() + a.get_den() * b.get_num());
  double new_den = (a.get_den() * b.get_den());
  return rational_t(new_num, new_den);                  
}


// Sobrecarga resta
rational_t operator-(const rational_t& a, const rational_t& b)
{
  // rellenar código
  double new_num = (a.get_num() * b.get_den() - a.get_den() * b.get_num());
  double new_den = (a.get_den() * b.get_den());
  return rational_t(new_num, new_den);  
}


// Sobrecarga multiplicación
rational_t operator*(const rational_t& a, const rational_t& b)
{
  // rellenar código
  return rational_t(a.get_num() * b.get_num(), a.get_den() * b.get_den());
}


// Sobrecarga división
rational_t operator/(const rational_t& a, const rational_t& b)
{
  // rellenar código
  return rational_t(a.get_num() * b.get_den(), a.get_den() * b.get_num());
}



// E/S
// Entrada
void rational_t::write(ostream& os) const
{
  os << get_num() << "/" << get_den() << "=" << value() << endl;
}


// Salida
void rational_t::read(istream& is)
{
  is >> num_ >> den_;
  assert(den_ != 0);
}


// Sobrecarga operador de salida
ostream& operator<<(ostream& os, const rational_t& r)
{
  r.write(os);
  return os;
}

// Sobrecarga operador de entrada
istream& operator>>(istream& is, rational_t& r)
{
  r.read(is);
  return is;
}