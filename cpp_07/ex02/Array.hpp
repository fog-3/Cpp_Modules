/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Array.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fosuna-g <fosuna-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:37:40 by fosuna-g          #+#    #+#             */
/*   Updated: 2026/12/14 18:52:37 by fosuna-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

template <typename T>
class Array
{
private:
	T *_array;
	unsigned int _length;

public:
	Array();
	Array(unsigned int n);
	Array(const Array<T> &other);

	Array<T> &operator=(const Array<T> &other);

	~Array();

	T &operator[](unsigned int index);
	const T &operator[](unsigned int index) const;

	unsigned int size() const;
};

template <typename T>
Array<T>::Array() : _array(NULL), _length(0)
{
	std::cout << "Array - default constructor called" << std::endl;
}

template <typename T>
Array<T>::Array(unsigned int n) : _array(new T[n]()), _length(n)
{
	std::cout << "Array - parametric constructor called" << std::endl;
}

template <typename T>
Array<T>::Array(const Array<T>& other) : _array(NULL), _length(0)
{
    std::cout << "Array - copy constructor called" << std::endl;
    *this = other;
}

template <typename T>
Array<T>& Array<T>::operator=(const Array<T>& src)
{
    if (this != &src)
    {
        T* newArray = new T[src._length]();

        try
        {
            for (unsigned int i = 0; i < src._length; i++)
                newArray[i] = src._array[i];
        }
        catch (std::exception& e)
        {
            delete[] newArray;
            throw;
        }

        delete[] _array;

        _array = newArray;
        _length = src._length;
    }

    return *this;
}

template <typename T>
T& Array<T>::operator[](unsigned int index){
	if (index >= this->_length) throw std::out_of_range("Index out of bounds");
	return this->_array[index];
}

template <typename T>
const T& Array<T>::operator[](unsigned int index) const
{
    if (index >= _length)
        throw std::out_of_range("Index out of bounds");

    return _array[index];
}

template <typename T>
unsigned int Array<T>::size() const {
	return this->_length;
}

template <typename T>
Array<T>::~Array() {
	delete[] this->_array;
	std::cout << "Array - destructor called" << std::endl;
}
