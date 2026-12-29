#include <iostream>
#include <cstdlib>
#include <windows.h>

void input(int* str, int* row) {

	do {
		std::cout << "Enter str (more than 3):\t";
		std::cin >> *str;

		std::cout << "Enter row (more than 3):\t";
		std::cin >> *row;
		Sleep(500);
		std::system("cls");


		if (*str < 3 || *row < 3) {
			std::cout << "The entered numbers do not meet the required parameters. Please try again.\n";
			continue;
		}
		else {
			break;
		}

	} while (true);
};

char** create_two_dim_array(int* xVector, int* yVector) {

	char** array = new char* [*xVector] {};
	for (int i = 0; i < *xVector; ++i) {
		array[i] = new char [*yVector] {};
		for (int y = 0; y < *yVector; y++) {
			array[i][y] = '-';
		};
	};
	return array;

};
//-------------------//

void fill_two_dim_array(char** array, int* str, int* row) {

	int str_1;
	int row_1;
	
	for (int a = 1;;++a) {

		std::cout << "Multiplication table \n";
		for (int i = 0; i < *str; ++i) {
			for (int j = 0; j < *row; ++j) {
				std::cout << array[i][j] << '\t';
			};
			std::cout << std::endl;
		};

		std::cout << "Enter the live cell number - " << a << "\n";
		std::cout << "String:\t";
		std::cin >> str_1;
		std::cout << "Row\t";
		std::cin >> row_1;

		if (*str < str_1 || (str_1 <= 0)) {
			std::cout << "Number out of range!!!\n";
			Sleep(1000);
			std::system("cls");
			--a;
			continue;
		};

		if (*row < row_1 || row_1 <= 0) {
			std::cout << "Number out of range!!!\n";
			Sleep(1000);
			std::system("cls");
			--a;
			continue;
		};

		if (array[str_1-1][row_1-1] == '*') {
			std::cout << "Try again!!!";
			Sleep(400);
			std::system("cls");
			--a;
			continue;
		}

		array[str_1 - 1][row_1 - 1] = '*';

		std::cout << "Enter 0 to stop filling the cells, 1 to continue\n";
		int x{};
		std::cin >> x;
		if (x == 1) {
			Sleep(500);
			std::system("cls");
			continue;
			

		}
		else { 
			Sleep(500);
			std::system("cls");
			break; 
		
		};
		
	}
}

//-------------------//


void step_body(char** arr, char** arr_temp, int* str, int* row, int* step) {

	*step = 0;

	for (int i = 1; i < (*str - 1); ++i) {
		for (int y = 1; y < (*row - 1); ++y) {

			int a = 0;
			arr_temp[i+1][y+1] = arr[i][y];

			if (arr[i - 1][y - 1] == '*') { ++a; };
			if (arr[i - 1][y] == '*') { ++a; };
			if (arr[i - 1][y + 1] == '*') { ++a; };
			if (arr[i][y - 1] == '*') { ++a; };
			if (arr[i][y + 1] == '*') { ++a; };
			if (arr[i + 1][y - 1] == '*') { ++a; };
			if (arr[i + 1][y] == '*') { ++a; };
			if (arr[i + 1][y + 1] == '*') { ++a; };

			if (a == 3) {
				arr_temp[i+1][y+1] = '*';
				a = 1;
			}
			else if (2 > a || a > 3) {
				arr_temp[i][y] = '-';
				a = 0;
			}
			else { a = 0; };
			*step = *step + a;

		};
	};
};


//----------------//

void print_two_dim_array(char** array, int* xVector, int* yVector) {
	std::cout << "Multiplication table \n";
	for (int i = 0; i < *xVector; ++i) {
		for (int j = 0; j < *yVector; ++j) {
			std::cout << array[i][j] << '\t';
		};
		std::cout << std::endl;
	};
};

//----------------//

void overwriting_the_array(char** arr, char** arr_temp, int* str, int* row, int* check_2) {
	int a{ 0 };
	for (int i = 0; i < *str; ++i) {
		for (int y = 0; y < *row; ++y) {
			arr[i][y] = arr_temp[i+1][y+1];
			if (arr[i][y] == '*') {
				++a;
			};
		};
	}
	*check_2 = a;

}

//----------------//


int main(int argc, char** argv) {

	int str{ 0 };
	int row{ 0 };
	int str_2{ 0 };
	int row_2{ 0 };
	int step{ 0 };

	int check{ 1 };
	int check_2{ 0 };


	input(&str, &row);

	str_2 = str + 2;
	row_2 = row + 2;

	char** createTwoDimArray{ create_two_dim_array(&str, &row) };

	char** createTwoDimArray_temporary{ create_two_dim_array(&str_2, &row_2)};

	fill_two_dim_array(createTwoDimArray, &str, &row);

	print_two_dim_array(createTwoDimArray, &str, &row);


	do {
		Sleep(1000);
		std::system("cls");

		++check;
		check_2 = 0;

		step_body(createTwoDimArray, createTwoDimArray_temporary, &str, &row, &step);

		overwriting_the_array(createTwoDimArray, createTwoDimArray_temporary, &str, &row, &check_2);

		print_two_dim_array(createTwoDimArray, &str, &row);

		std::cout << " Generation is "<<check << "\t";
		std::cout << "Alive cells - "<<check_2 << "\t\t";


		if (check_2 == 0) {
			std::cout << "The world is dead. Game over!";
			break;
		};

		if (check_2 == (str * row)) {
			std::cout << "YOU WIN!!!";
			break;
		};

		if (step == 0) {
			std::cout << "The world is stagnated. Game over!";
			break;
		};


	} while (step != 0 || check_2 != 0);

};
