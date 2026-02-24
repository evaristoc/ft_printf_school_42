/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecarabal <ecarabal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 23:37:11 by ecarabal          #+#    #+#             */
/*   Updated: 2025/11/28 23:37:11 by ecarabal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/**
 * @brief outputs the long @p val to the specified file descriptor
 * @p fd into the base of values represented in a string @p base ; the 
 * function is designed to handle signed integers, making a use of long
 * as type as well as handling a negative sign when present
  * @warning it use the long to handle ALL entries
 */
void	u_putnbr_fd_base(long val, int fd, char *base)
{
	unsigned int	base_len;
	char			digit;

	base_len = (unsigned int)ft_strlen(base);
	if (val < 0 && base_len == 10)
	{
		ft_putchar_fd('-', fd);
		val *= -1;
	}
	if (val >= base_len)
		u_putnbr_fd_base(val / base_len, fd, base);
	digit = base[val % base_len];
	ft_putchar_fd(digit, fd);
}

/**
 * @brief outputs the unsigned long long @p val to the specified file descriptor
 * @p fd into the base of values represented in a string @p base ; the 
 * function is designed to specifically handle unsigned integers
 * @warning it uses the unsigned long long to handle ALL entries
 */
void	u_putnbr_fd_base_uns(unsigned long val, int fd, char *base)
{
	unsigned int	base_len;
	char			digit;

	base_len = (unsigned int)ft_strlen(base);
	if (val >= base_len)
	{
		u_putnbr_fd_base_uns(val / base_len, fd, base);
	}
	digit = base[val % base_len];
	ft_putchar_fd(digit, fd);
}

/**
 * @brief this function is part of a pattern using 
 * a compound literal initializer to setup the base; 
 * the function accepts a enum @p b to get data from 
 * a -private-  * struct of string array (bases) and 
 * organize the corresponding bases by the values
 * of the enum
 * @struct bases (t_bases; of array of string 
 * named base and size SENTINEL_BASE)
 * @enum b
 * @param[in] b
 * @return the base value (str) from the arr 
 * of strings of type t_bases
 */
char	*base_init(t_base_enum b)
{
	t_bases	bases;

	bases = (t_bases)
	{
		.base = {
	[DEC_BASE] = "0123456789",
	[HEX_BASE_LO] = "0123456789abcdef",
	[HEX_BASE_UP] = "0123456789ABCDEF",
	[SENTINEL_BASE] = "",
	}
	};
	return (bases.base[b]);
}
