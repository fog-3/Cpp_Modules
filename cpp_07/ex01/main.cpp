/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fosuna-g <fosuna-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:37:31 by fosuna-g          #+#    #+#             */
/*   Updated: 2026/12/14 16:37:36 by fosuna-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include "iter.hpp"

template <typename T>
void print(const T& value)
{
    std::cout << value << std::endl;
}

void printSquare(int number)
{
    std::cout << number * number << std::endl;
}

void increment(int& number)
{
    number++;
}

int main()
{
    int numbers[] = {1, 2, 3};
    const int constants[] = {10, 20, 30};
    std::string strings[] = {"Hello", "World", "42"};
    double decimals[] = {1.5, 2.7, 3.14};

    std::cout << "\n===== ORIGINAL ARRAY =====\n";
    ::iter(numbers, 3, print<int>);

    std::cout << "\n===== SQUARE =====\n";
    ::iter(numbers, 3, printSquare);

    std::cout << "\n===== MODIFY ARRAY =====\n";
    ::iter(numbers, 3, increment);
    ::iter(numbers, 3, print<int>);

    std::cout << "\n===== CONST ARRAY =====\n";
    ::iter(constants, 3, print<int>);

    std::cout << "\n===== STRINGS =====\n";
    ::iter(strings, 3, print<std::string>);

    std::cout << "\n===== DOUBLES =====\n";
    ::iter(decimals, 3, print<double>);

    std::cout << "\n===== EMPTY ARRAY TEST =====\n";
    ::iter(numbers, 0, print<int>);

    std::cout << "\n===== END OF TESTS =====\n";

    return 0;
}
