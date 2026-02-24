/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handler_str.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecarabal <ecarabal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 23:36:46 by ecarabal          #+#    #+#             */
/*   Updated: 2025/11/28 23:36:46 by ecarabal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/**
 * @brief handler of %s specifier
 */
int	handler_str(t_poly *allargs)
{
	char	*entry;

	entry = va_arg(allargs->argscpy, char *);
	if (entry == NULL)
	{
		entry = "(null)";
	}
	ft_putstr_fd(entry, 1);
	return (ft_strlen(entry));
}
