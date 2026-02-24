/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handler_hex_up.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecarabal <ecarabal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 23:36:09 by ecarabal          #+#    #+#             */
/*   Updated: 2025/12/04 20:16:42 by ecarabal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/**
 * @brief handler of %X specifier
 */
int	handler_hex_up(t_poly *allargs)
{
	unsigned int	entry;

	entry = va_arg(allargs->argscpy, unsigned int);
	u_putnbr_fd_base_uns(entry, 1, base_init(HEX_BASE_UP));
	return (ft_numlen(entry, 16));
}
