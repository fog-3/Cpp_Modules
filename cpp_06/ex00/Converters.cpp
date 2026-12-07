/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Converters.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernando <fernando@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:56:28 by fosuna-g          #+#    #+#             */
/*   Updated: 2026/12/06 09:50:02 by fernando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

void	printSpecial(const std::string& str)
{
	if (str == "nan" || str == "nanf")
	{
		std::cout << "char: impossible" << std::endl; 
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: nanf" << std::endl;
		std::cout << "double: nan" << std::endl;
	}
	else if (str == "+inf" || str == "+inff")
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: +inff" << std::endl;
		std::cout << "double: +inf" << std::endl;
	}
	else if (str == "-inf" || str == "-inff")
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: -inff" << std::endl;
		std::cout << "double: -inf" << std::endl;
	}
}

void	printImpossible()
{
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	std::cout << "float: impossible" << std::endl;
	std::cout << "double: impossible" << std::endl;
}

void	convertChar(const std::string& str)
{
	char	c = 0;

	if (str.length() == 1)
		c = str[0];
	else
		c = str[1];
	std::cout << "char: ";
	if (std::isprint(static_cast<unsigned char>(c)))
		std::cout << "'" << c << "'" << std::endl;
	else
		std::cout << "Non displayable" << std::endl;
	std::cout << "int: " << static_cast<int>(c) << std::endl;
	std::cout << "float: " << static_cast<float>(c) << ".0f" << std::endl;
	std::cout << "double: " << static_cast<double>(c) << ".0" << std::endl;
}

void	convertInt(const std::string& str)
{
	char* end = NULL;

	errno = 0;
	long l = std::strtol(str.c_str(), &end, 10);

	if (end == str.c_str() || *end != '\0')
	{
		printImpossible();
		return;
	}

	if (errno == ERANGE || l < MIN_INT || l > MAX_INT)
	{
		convertDouble(str);
		return;
	}

	int value = static_cast<int>(l);
	
	std::cout << "char: ";
	if (value < 0 || value > 127)
		std::cout << "impossible" << std::endl;
	else
	{
		if (std::isprint(static_cast<unsigned char>(value)))
			std::cout << "'" << static_cast<char>(value) << "'" << std::endl;
		else
			std::cout << "Non displayable" << std::endl;
	}
	std::cout << "int: " << value << std::endl;
	std::cout << std::fixed << std::setprecision(1);
	std::cout << "float: " << static_cast<float>(value) << "f" << std::endl;
	std::cout << "double: " << static_cast<double>(value) << std::endl;
}

void	convertFloat(const std::string& str)
{
	char* end = NULL;

	errno = 0;
	double parsed = std::strtod(str.c_str(), &end);

	if (errno == ERANGE || end == str.c_str()
		|| *end != 'f' || *(end + 1) != '\0')
	{
		printImpossible();
		return;
	}

	if (parsed < MIN_FLOAT || parsed > MAX_FLOAT)
	{
		printImpossible();
		return;
	}

	float f = static_cast<float>(parsed);
	bool isWhole = (std::floor(f) == f);

	std::cout << "char: ";
	if (f < 0 || f > 127)
		std::cout << "impossible" << std::endl;
	else
	{
		if (std::isprint(static_cast<unsigned char>(f)))
			std::cout << "'" << static_cast<char>(f) << "'" << std::endl;
		else 
			std::cout << "Non displayable" << std::endl;
	}
	
	std::cout << "int: ";
	if (static_cast<double>(f) < MIN_INT
		|| static_cast<double>(f) > MAX_INT)
		std::cout << "impossible" << std::endl;
	else
		std::cout << static_cast<int>(f) << std::endl;
	
	if (isWhole)
	    std::cout << std::fixed << std::setprecision(1);

	std::cout << "float: " << f << "f" << std::endl;
	std::cout << "double: " << static_cast<double>(f) << std::endl;
}

void	convertDouble(const std::string& str)
{
	char* end = NULL;

	errno = 0;
	double d = std::strtod(str.c_str(), &end);

	if (errno == ERANGE || end == str.c_str() || *(end) != '\0')
	{
		printImpossible();
		return;
	}

	if (d < MIN_DOUBLE || d > MAX_DOUBLE)
	{
		printImpossible();
		return;
	}
	
	bool isWhole = (std::floor(d) == d);
	
	std::cout << "char: ";
	if (d < 0 || d > 127)
		std::cout << "impossible" << std::endl;
	else
	{
		if (std::isprint(static_cast<unsigned char>(d)))
			std::cout << "'" << static_cast<char>(d) << "'" << std::endl;
		else 
			std::cout << "Non displayable" << std::endl;
	}

	std::cout << "int: ";
	if (d < MIN_INT || d > MAX_INT)
		std::cout << "impossible" << std::endl;
	else
		std::cout << static_cast<int>(d) << std::endl;

	std::cout << "float: ";
	if (d < MIN_FLOAT || d > MAX_FLOAT)
		std::cout << "impossible" << std::endl;
	else
	{
		float f = static_cast<float>(d);

		if (std::floor(f) == f)
			std::cout << std::fixed << std::setprecision(1);

		std::cout << f << "f" << std::endl;
	}

	std::cout.unsetf(std::ios::floatfield);
	std::cout << std::setprecision(6);

	std::cout << "double: ";
	if (isWhole)
		std::cout << std::fixed << std::setprecision(1);

	std::cout << d << std::endl;
}
