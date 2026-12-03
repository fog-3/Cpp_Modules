/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fosuna-g <fosuna-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:09:03 by fosuna-g          #+#    #+#             */
/*   Updated: 2026/12/03 18:26:43 by fosuna-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <iomanip>
#include "Serializer.hpp"
#include "Data.hpp"

int main()
{
    Data* data = new Data;
    data->str = "Hello, World!";

    std::cout << "\n===== ORIGINAL DATA =====" << std::endl;
    std::cout << "Value:   " << data->str << std::endl;
    std::cout << "Address: " << data << std::endl;

    uintptr_t serialized = Serializer::serialize(data);

    std::cout << "\n===== SERIALIZATION =====" << std::endl;
    std::cout << "Decimal: " << serialized << std::endl;
    std::cout << "Hexadecimal: 0x" << std::hex
              << serialized << std::dec << std::endl;

    Data* deserialized = Serializer::deserialize(serialized);

    std::cout << "\n===== DESERIALIZATION =====" << std::endl;
    std::cout << "Value:   " << deserialized->str << std::endl;
    std::cout << "Address: " << deserialized << std::endl;

    std::cout << "\n===== VERIFICATION =====" << std::endl;

    if (data == deserialized)
        std::cout << "[OK] Both pointers are equal" << std::endl;
    else
        std::cout << "[KO] Pointers are different" << std::endl;

    deserialized->str = "Modified through deserialized pointer";

    std::cout << "\n===== SHARED MEMORY =====" << std::endl;
    std::cout << "Original:     " << data->str << std::endl;
    std::cout << "Deserialized: " << deserialized->str << std::endl;

    delete data;

    return 0;
}
