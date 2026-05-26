#include "ScalarConverter.hpp"

#include <cctype>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

ScalarConverter::ScalarConverter(void)
{
}

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
	(void)other;
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other)
{
	(void)other;
	return (*this);
}

ScalarConverter::~ScalarConverter(void)
{
}

static bool	isPseudoLiteral(const std::string &literal)
{
	return (literal == "nan" || literal == "nanf"
		|| literal == "+inf" || literal == "-inf"
		|| literal == "+inff" || literal == "-inff");
}

static void	printPseudo(const std::string &literal)
{
	std::string floatValue;
	std::string doubleValue;

	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	if (literal == "nan")
	{
		floatValue = "nanf";
		doubleValue = "nan";
	}
	else if (literal == "nanf")
	{
		floatValue = "nanf";
		doubleValue = "nan";
	}
	else if (literal == "+inf")
	{
		floatValue = "+inff";
		doubleValue = "+inf";
	}
	else if (literal == "-inf")
	{
		floatValue = "-inff";
		doubleValue = "-inf";
	}
	else if (literal == "+inff")
	{
		floatValue = "+inff";
		doubleValue = "+inf";
	}
	else if (literal == "-inff")
	{
		floatValue = "-inff";
		doubleValue = "-inf";
	}
	std::cout << "float: " << floatValue << std::endl;
	std::cout << "double: " << doubleValue << std::endl;
}

static bool	isCharLiteral(const std::string &literal)
{
	return (literal.size() == 1 && !std::isdigit(static_cast<unsigned char>(literal[0])));
}

static bool	parseNumeric(const std::string &literal, double &value)
{
	char		*endptr = NULL;
	std::string token = literal;

	if (token.size() > 1 && token[token.size() - 1] == 'f')
		token.erase(token.size() - 1);
	value = std::strtod(token.c_str(), &endptr);
	return (endptr != token.c_str() && *endptr == '\0');
}

static bool	isDisplayableChar(int c)
{
	return (c >= 32 && c <= 126);
}

static void	printChar(double value)
{
	if (!std::isfinite(value) || std::floor(value) != value || value < 0.0 || value > 127.0)
	{
		std::cout << "char: impossible" << std::endl;
		return ;
	}
	if (!isDisplayableChar(static_cast<int>(value)))
	{
		std::cout << "char: Non displayable" << std::endl;
		return ;
	}
	std::cout << "char: '" << static_cast<char>(value) << "'" << std::endl;
}

static void	printInt(double value)
{
	if (!std::isfinite(value) || std::floor(value) != value
		|| value < static_cast<double>(INT_MIN)
		|| value > static_cast<double>(INT_MAX))
	{
		std::cout << "int: impossible" << std::endl;
		return ;
	}
	std::cout << "int: " << static_cast<int>(value) << std::endl;
}

static void	printFloat(double value)
{
	float	f = static_cast<float>(value);

	std::cout << "float: ";
	if (std::isnan(f))
		std::cout << "nanf";
	else if (std::isinf(f))
		std::cout << (f < 0 ? "-inff" : "+inff");
	else if (std::floor(f) == f)
		std::cout << std::fixed << std::setprecision(1) << f << 'f';
	else
		std::cout << std::setprecision(7) << f << 'f';
	std::cout << std::endl;
}

static void	printDouble(double value)
{
	std::cout << "double: ";
	if (std::isnan(value))
		std::cout << "nan";
	else if (std::isinf(value))
		std::cout << (value < 0 ? "-inf" : "+inf");
	else if (std::floor(value) == value)
		std::cout << std::fixed << std::setprecision(1) << value;
	else
		std::cout << std::setprecision(15) << value;
	std::cout << std::endl;
}


void	ScalarConverter::convert(const std::string &literal)
{
	double	value;

	if (isPseudoLiteral(literal))
	{
		printPseudo(literal);
		return ;
	}
	if (isCharLiteral(literal))
		value = static_cast<double>(literal[0]);
	else if (!parseNumeric(literal, value))
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: impossible" << std::endl;
		std::cout << "double: impossible" << std::endl;
		return ;
	}
	printChar(value);
	printInt(value);
	printFloat(value);
	printDouble(value);
}
