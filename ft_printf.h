/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecarabal <ecarabal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 20:48:10 by ecarabal          #+#    #+#             */
/*   Updated: 2025/11/28 20:48:10 by ecarabal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H
# include <stdlib.h>
# include <unistd.h>
# include <stdarg.h>
# include <stdint.h>
# include <limits.h>
# include "./libft/libft.h"
# define SPECIFIERS "cspdiuxX%"
# define NUM_SPECIFIERS 128

/**
 * @brief a struct of va_list @p argscpy 
 * and a char @p literal
 */
typedef struct t_poly
{
	va_list	argscpy;
	char	literal;
}	t_poly;

/**
 * @brief a type of generic function called @p t_handler_func
 * that accepts a @p allargs of type t_poly (a way to simulate
 * a pseudo polymorphism)
 */
typedef int	(*t_handler_func)(t_poly *allargs);

/**
 * @brief enum of BASES, with a SENTINEL_BASE as last value
 */
typedef enum t_base_enum
{
	DEC_BASE,
	HEX_BASE_LO,
	HEX_BASE_UP,
	SENTINEL_BASE
}	t_base_enum;

/**
 * @brief struct of array of strings; array is called @p base
 * and has a size of SENTINEL_BASE
 */
typedef struct t_bases
{
	char	*base[SENTINEL_BASE + 1];
}	t_bases;

/*DECLARATIONS*/

/*helpers*/

void	u_putnbr_fd_base(long val, int fd, char *base);
void	u_putnbr_fd_base_uns(unsigned long val, int fd, char *base);
char	*base_init(t_base_enum b);

/*handlers of signature "t_handler_func"*/

int		handler_char(t_poly *args);
int		handler_str(t_poly *args);
int		handler_ptr(t_poly *args);
int		handler_dec(t_poly *args);
int		handler_int(t_poly *args);
int		handler_uns(t_poly *args);
int		handler_hex(t_poly *args);
int		handler_hex_up(t_poly *args);
int		handler_literal(t_poly *args);

/*core function*/

int		ft_printf(const char *format, ...);
#endif