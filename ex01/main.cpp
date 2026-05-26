#include "Serializer.hpp"

#include <iomanip>
#include <iostream>

int	main(void)
{
	Data		data;
	Data		*restored;
	uintptr_t	serialized;

	data.id = 42;
	data.name = "cpp06 ex01";
	data.score = 98.5;

	serialized = Serializer::serialize(&data);
	restored = Serializer::deserialize(serialized);

	std::cout << "original address  : " << &data << std::endl;
	std::cout << "serialized value  : " << serialized << std::endl;
	std::cout << "restored address  : " << restored << std::endl;
	std::cout << "same pointer      : " << std::boolalpha << (&data == restored) << std::endl;
	std::cout << "data.id           : " << restored->id << std::endl;
	std::cout << "data.name         : " << restored->name << std::endl;
	std::cout << "data.score        : " << std::fixed << std::setprecision(1) << restored->score << std::endl;
	return (0);
}
