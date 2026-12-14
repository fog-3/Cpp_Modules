/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   whatever.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fosuna-g <fosuna-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:37:16 by fosuna-g          #+#    #+#             */
/*   Updated: 2026/12/14 16:37:19 by fosuna-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WHATEVER_HPP
#define WHATEVER_HPP

template <typename T>
void swap (T& a, T& b)
{
    T aux = a;
    a = b;
    b = aux;
}

template <typename T>
T min (const T a, const T b)
{
    return (a < b ? a : b);
}

template <typename T>
T max (const T a, const T b)
{
    return (a > b ? a : b);
}

#endif