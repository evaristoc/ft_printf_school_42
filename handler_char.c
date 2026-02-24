/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handler_char.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecarabal <ecarabal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 23:35:23 by ecarabal          #+#    #+#             */
/*   Updated: 2025/11/28 23:35:23 by ecarabal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/**
 * @brief handler of %c specifier
 */
int	handler_char(t_poly *allargs)
{
	allargs->literal = (char)va_arg(allargs->argscpy, int);
	return (handler_literal(allargs));
}
