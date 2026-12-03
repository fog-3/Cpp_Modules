/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fosuna-g <fosuna-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:52:21 by fosuna-g          #+#    #+#             */
/*   Updated: 2026/12/03 17:45:16 by fosuna-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter(void) {}

ScalarConverter::ScalarConverter(ScalarConverter const &src)
{
	*this = src;
}

ScalarConverter::~ScalarConverter(void){}

ScalarConverter	&ScalarConverter:: operator=(ScalarConverter const &src)
{
	(void)src;
	return *this;
}

void ScalarConverter::convert(const std::string& str) 
{
	LiteralType type = detectType(str);
	switch (type)
	{
		case INVALID:
			std::cout << "Invalid input you have to use a char/ int/ float/ or double/" << std::endl;
			break;
		case SPECIAL:
			printSpecial(str);
			break;
		case CHAR:
			convertChar(str);
			break;
		case INT:
			convertInt(str);
			break;
		case FLOAT:
			convertFloat(str);
			break;
		case DOUBLE:
			convertDouble(str);
			break;
	}
}
