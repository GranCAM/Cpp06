#include "Functions.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>

int	main(void)
{
	Base	*generated;

	std::srand(static_cast<unsigned int>(std::time(NULL)));
	generated = generate();
	std::cout << "Pointer identify: ";
	identify(generated);
	std::cout << "Reference identify: ";
	identify(*generated);
	delete generated;
	return (0);
}
