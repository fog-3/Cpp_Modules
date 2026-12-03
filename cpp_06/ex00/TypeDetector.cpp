/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TypeDetector.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fosuna-g <fosuna-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:56:31 by fosuna-g          #+#    #+#             */
/*   Updated: 2026/12/03 18:02:40 by fosuna-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

static int isSpecial(const std::string& str) {
	if (str == "nan" || str == "nanf" || str == "+inf" || str == "+inff" || str == "-inf" || str == "-inff")
		return 1;
	return 0;
}

static int isChar(const std::string& str) {
	int len = str.length();
	if (len == 1 && !isdigit(str[0]))
		return 1;
	if (len == 3 && str[0] == '\'' && str[2] == '\'')
		return 1;
	return 0;
}

static int isInt(const std::string& str, int &len) {
	int i = 0;
	bool flag = false;

	if (str[0] == '-' || str[0] == '+')
	{
		i++;
		flag = true;
	}
	while ((str[i] && len > 0 && len < 12) || (str[i] && !flag && len > 0 && len < 11))
	{
		if (!isdigit(str[i]))
			return 0;
		i++;
	}
	return 1;
}

static int isFloat(const std::string& str, int &len, int &dot) {
	for (int j = dot - 1; j >= 0; j--)
	{
		if (!isdigit(str[j]) && j != 0)
			return 0;
		if (!isdigit(str[j]) && j == 0 && str[j] != '+' && str[j] != '-')
			return 0;
	}
	for (size_t i = dot + 1; i < len; i++)
	{
		if (!isdigit(str[i]) && str[i] != 'f')
			return 0;
		if (str[i] == 'f' && i != len - 1)
			return 0;
	}
	return 1;
}

LiteralType detectType(const std::string& str) {
	int dot = str.find('.');
	int f = str.find('f');
	int len = str.length();
	
	if (dot == std::string::npos) {
		if (isSpecial(str))
			return SPECIAL;
		else if(isChar(str))
			return CHAR;
		else if (isInt(str, len))
			return INT;
	}
	if (f != std::string::npos && dot != std::string::npos) {
		if (isFloat(str, len, dot))
			return FLOAT;
	}
	else if (f == std::string::npos && dot == std::string::npos)
		return DOUBLE;
	return INVALID;
}
