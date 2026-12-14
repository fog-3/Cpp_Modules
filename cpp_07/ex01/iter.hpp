/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   iter.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fosuna-g <fosuna-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:37:26 by fosuna-g          #+#    #+#             */
/*   Updated: 2026/12/14 16:37:28 by fosuna-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <cstddef>

template <typename T, typename F>
void iter(T *addr, const std::size_t size, F function) {
    std::size_t i = 0;

    while (i < size)
    {
        function(addr[i]);
        i++;
    }
}
