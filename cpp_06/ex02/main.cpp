/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernando <fernando@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:47:01 by fosuna-g          #+#    #+#             */
/*   Updated: 2026/12/07 22:54:55 by fernando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

Base* generate()
{
    int randomNum = std::rand() % 3;

    switch (randomNum)
    {
        case 0:
            return new A();
        case 1:
            return new B();
        case 2:
            return new C();
        default:
            return NULL;
    }
}

void identify(Base *p)
{
    if (dynamic_cast<A*>(p))
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(p))
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C*>(p))
        std::cout << "C" << std::endl;
    else
        std::cout << "Unknown type" << std::endl;
}


void identify(Base &p)
{
    try
    {
        (void)dynamic_cast<A&>(p);
        std::cout << "A" << std::endl;
        return;
    }
    catch (const std::exception&) {}

    try
    {
        (void)dynamic_cast<B&>(p);
        std::cout << "B" << std::endl;
        return;
    }
    catch (const std::exception&) {}

    try
    {
        (void)dynamic_cast<C&>(p);
        std::cout << "C" << std::endl;
        return;
    }
    catch (const std::exception&) {}

    std::cout << "Unknown type" << std::endl;
}

int main()
{
    std::srand(std::time(NULL));

    std::cout << "\n===== RANDOM GENERATION =====\n";

    for (int i = 0; i < 10; i++)
    {
        Base* p = generate();

        std::cout << "\nTest " << i + 1 << std::endl;

        std::cout << "Identify by pointer:   ";
        identify(p);

        std::cout << "Identify by reference: ";
        identify(*p);

        delete p;
    }

    std::cout << "\n===== KNOWN TYPES =====\n";

    A a;
    B b;
    C c;

    std::cout << "\nExpected: A" << std::endl;
    identify(&a);
    identify(a);

    std::cout << "\nExpected: B" << std::endl;
    identify(&b);
    identify(b);

    std::cout << "\nExpected: C" << std::endl;
    identify(&c);
    identify(c);

    std::cout << "\n===== UNKNOWN TYPE =====\n";

    Base base;
    identify(&base);
    identify(base);

    std::cout << "\n===== NULL POINTER =====\n";

    identify(static_cast<Base*>(NULL));

    std::cout << "\n===== END OF TESTS =====\n";

    return 0;
}
