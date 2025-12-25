// AUTOR: SEBASTIÁN LAYA GONZÁLEZ
// FECHA: 26 ABR 2023
// EMAIL: alu0101563985@ull.edu.es
// VERSION: 2.0
// ASIGNATURA: Algoritmos y Estructuras de Datos
// PRÁCTICA Nº: 5
// ESTILO: Google C++ Style Guide
// COMENTARIOS: Clase RPN (Reverse Polish Notation)

#ifndef RPNT_H_
#define RPNT_H_

#include <iostream>
#include <cctype>
#include <cmath>
// #include <cstdlib>

#include "queue_l_t.h"

// Clase RPN (Reverse Polish Notation)
template <class T> class rpn_t {
public:
  // constructor
  rpn_t(void) : stack_() {}

  // destructor
  ~rpn_t() {}

  // operaciones
  const double evaluate(queue_l_t<char> &);

private:
  T stack_;
  void operate_(const char operador);
};


// método que permite conocer el resultado de una serie de operaciones
template <class T>
const double rpn_t<T>::evaluate(queue_l_t<char> &q)
{

  while (!q.empty())
  {
    char c = q.front();
    q.pop();
    std::cout << "Sacamos de la cola un carácter: " << c;

    if (isdigit(c))
    {
      double i = c - '0';
      // poner código
      stack_.push(i);
      std::cout << " (es un dígito) " << std::endl
                << "   Lo metemos en la pila..." << std::endl;
    }
    else
    {
      std::cout << " (es un operador)" << std::endl;
      // poner código
      operate_(c);
    }
  }
  // poner código
  return stack_.top();
}

template <class T> void rpn_t<T>::operate_(const char c)
{
  assert(c == '+' || c == '-' || c == '*' || c == '/' || c == 'r' || c == '^' || c == 'l' || c == 'c');

  // poner código
  double first_operand, second_operand, result;
  std::cout << "   Sacamos de la pila un operando: ";
  second_operand = stack_.top();
  stack_.pop();
  std::cout << second_operand << std::endl;
  // poner código
  if (c != 'r' && c != 'c' && c != 'l')
  {
    std::cout << "   Sacamos de la pila otro operando: ";
    first_operand = stack_.top();
    stack_.pop();
    std::cout << first_operand << std::endl;
  }
  switch (c)
  // operadores
  {
  case '+':
    result = first_operand + second_operand;
    break;

  case '-':
    result = first_operand - second_operand;
    break;

  case '*':
    result = first_operand * second_operand;
    break;

  case '/':
    result = first_operand / second_operand;
    break;

  case '^':
    result = pow(first_operand, second_operand);
    break;

  case 'r':
    result = sqrt(second_operand);
    break;

  case 'l':
    result = log2(second_operand);
    break;

  case 'c':
    result = second_operand * second_operand;
    break;

  default:
    std::cout << "Error: no se insertó ningún carácter válido." << std::endl;
    exit(EXIT_SUCCESS);
  }

  // poner código
  stack_.push(result);
  std::cout << "   Metemos en la pila el resultado: " << result << std::endl;
}

#endif // RPNT_H_
