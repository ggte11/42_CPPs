#include "Bureaucrat.hpp"

int main()
{
	Bureaucrat average("Normal", 75);
	std::cout << average << std::endl;
	Bureaucrat highest("Highest", 1);
	try
	{
		highest.incrementgrade();
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	Bureaucrat lowest("Lowest", 150);
	try
	{
		lowest.decrementgrade();
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	try
	{
		Bureaucrat invalidHigh("TooHigh", 0);
		std::cout << invalidHigh << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	try
	{
		Bureaucrat invalidLow("TooLow", 151);
		std::cout << invalidLow << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	return 0;
}