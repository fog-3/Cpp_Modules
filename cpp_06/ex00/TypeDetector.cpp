/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TypeDetector.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fosuna-g <fosuna-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:56:31 by fosuna-g          #+#    #+#             */
/*   Updated: 2026/12/03 19:35:11 by fosuna-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

static bool isSpecial(const std::string& str) {
	if (str == "nan" || str == "nanf" || str == "+inf" || str == "+inff" || str == "-inf" || str == "-inff")
		return true;
	return false;
}

static bool isChar(const std::string& str) {
	size_t len = str.length();

    if (len == 1 && !std::isdigit(
        static_cast<unsigned char>(str[0])))
        return true;
	if (len == 3 && str[0] == '\'' && str[2] == '\'')
		return true;
	return false;
}

static bool isInt(const std::string& str) {
	size_t i = 0;

    if (str.empty())
        return false;    

    if (str[i] == '+' || str[i] == '-')
        i++;

    if (i == str.length())
        return false;

    while (i < str.length())
    {
        if (!std::isdigit(
                static_cast<unsigned char>(str[i])))
            return false;
        i++;
    }

    return true;
}

static bool isDecimal(const std::string& str) {
	size_t i = 0;
	bool hasDot = false;
	bool hasDigit = false;

    if (str.empty())
        return false;

	if (str[i] == '+' || str[i] == '-')
		i++;

	if (i == str.length())
		return false;

	while (i < str.length())
	{
		if (str[i] == '.' && !hasDot)
			hasDot = true;
		else if (str[i] == '.')
			return false;
        else if (!std::isdigit(
                static_cast<unsigned char>(str[i])))
            return false;
		if (!hasDigit && std::isdigit(
                static_cast<unsigned char>(str[i])))
            hasDigit = true;
		i++;
	}

	return hasDigit && hasDot;
}

static bool isFloat(const std::string& str) {
    if (str.empty())
        return false;

	if (str[str.length() - 1] != 'f')
        return false;

    return isDecimal(str.substr(0, str.length() - 1));
}

LiteralType detectType(const std::string& str) {
	
    if (str.empty())
        return INVALID;

    if (isSpecial(str))
        return SPECIAL;

    if (isChar(str))
        return CHAR;

    if (isInt(str))
        return INT;

    if (isFloat(str))
        return FLOAT;

    if (isDecimal(str))
        return DOUBLE;

    return INVALID;
}
