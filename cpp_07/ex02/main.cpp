/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fosuna-g <fosuna-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:37:44 by fosuna-g          #+#    #+#             */
/*   Updated: 2026/12/17 16:00:53 by fosuna-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include <cassert>
#include "Array.hpp"

int main()
{
    std::cout << "\n===== DEFAULT CONSTRUCTOR =====\n";

    Array<int> empty;
    assert(empty.size() == 0);

    std::cout << "\n===== VALUE INITIALIZATION =====\n";

    Array<int> original(3);

    assert(original.size() == 3);
    assert(original[0] == 0);
    assert(original[1] == 0);
    assert(original[2] == 0);

    original[0] = 10;
    original[1] = 20;
    original[2] = 30;

    std::cout << "\n===== COPY CONSTRUCTOR =====\n";

    Array<int> copy(original);

    assert(copy.size() == original.size());
    assert(copy[0] == original[0]);
    assert(&copy[0] != &original[0]);

    copy[0] = 99;
    assert(original[0] == 10);

    original[1] = 50;
    assert(copy[1] == 20);

    std::cout << "\n===== ASSIGNMENT OPERATOR =====\n";

    Array<int> assigned(10);
    assigned = original;

    assert(assigned.size() == original.size());
    assert(assigned[0] == original[0]);
    assert(&assigned[0] != &original[0]);

    assigned[0] = 200;
    assert(original[0] == 10);

    std::cout << "\n===== SELF ASSIGNMENT =====\n";

    Array<int>& alias = original;
    original = alias;

    assert(original[0] == 10);
    assert(original.size() == 3);

    std::cout << "\n===== CONST ARRAY =====\n";

    const Array<int> constant(original);

    assert(constant[0] == 10);
    assert(constant.size() == 3);

    std::cout << "\n===== STRING ARRAY =====\n";

    Array<std::string> strings(2);

    assert(strings[0].empty());

    strings[0] = "Hello";
    strings[1] = "World";

    Array<std::string> stringsCopy(strings);
    stringsCopy[0] = "Modified";

    assert(strings[0] == "Hello");

    std::cout << "\n===== OUT OF BOUNDS =====\n";

    try
    {
        original[-1] = 42;
        assert(false);
    }
    catch (const std::out_of_range& e)
    {
        std::cout << "[OK] " << e.what() << std::endl;
    }

    try
    {
        original[original.size()] = 42;
        assert(false);
    }
    catch (const std::out_of_range& e)
    {
        std::cout << "[OK] " << e.what() << std::endl;
    }

    try
    {
        std::cout << empty[0] << std::endl;
        assert(false);
    }
    catch (const std::out_of_range& e)
    {
        std::cout << "[OK] " << e.what() << std::endl;
    }

    std::cout << "\n===== EMPTY ASSIGNMENT =====\n";

    assigned = empty;
    assert(assigned.size() == 0);

    std::cout << "\n===== ALL TESTS PASSED =====\n";

    return 0;
}

// #define MAX_VAL 750
// int main(int, char**)
// {
//     Array<int> numbers(MAX_VAL);
//     int* mirror = new int[MAX_VAL];
//     srand(time(NULL));
//     for (int i = 0; i < MAX_VAL; i++)
//     {
//         const int value = rand();
//         numbers[i] = value;
//         mirror[i] = value;
//     }
//     //SCOPE
//     {
//         Array<int> tmp = numbers;
//         Array<int> test(tmp);
//     }

//     for (int i = 0; i < MAX_VAL; i++)
//     {
//         if (mirror[i] != numbers[i])
//         {
//             std::cerr << "didn't save the same value!!" << std::endl;
//             return 1;
//         }
//     }
//     try
//     {
//         numbers[-2] = 0;
//     }
//     catch(const std::exception& e)
//     {
//         std::cerr << e.what() << '\n';
//     }
//     try
//     {
//         numbers[MAX_VAL] = 0;
//     }
//     catch(const std::exception& e)
//     {
//         std::cerr << e.what() << '\n';
//     }

//     for (int i = 0; i < MAX_VAL; i++)
//     {
//         numbers[i] = rand();
//     }
//     delete [] mirror;//
//     return 0;
// }
