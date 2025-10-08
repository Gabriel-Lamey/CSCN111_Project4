// Coder Gabriel Lamey
// CSCN 111-002
// Date: October 7, 2025

// Preprocessor Libraries
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>

int main() {

	//Declare variables
	const int labelWidth = 25;
	const int valueWidth = 12;
	double quantityPurchased;
	double tax = .05;
	double quantityDouble;
	double priceDouble;
	double discountDouble1;
	double minimumDouble1;
	double discountDouble2;
	double minimumDouble2;
	double discountDouble3;
	double minimumDouble3;
	double discountEarned;
	double cost;
	double discountAmount;
	double subtotal;
	double taxAmount;
	double total;
	std::string selection;

	//Open File
	std::ifstream file("Product_list.txt");
	std::string line;

	if (!file.is_open()) {
		std::cerr << "Error opening file.\n";
		return 1;
	}

	//Menu display
	std::cout << "Welcome to Lamey Church Supplies!\n" << "The following products are available for purchase today:\n\n";
	std::cout << std::left
		<< std::setw(labelWidth) << "Product"
		<< std::setw(valueWidth) << "cost"
		<< std::setw(valueWidth) << "Qauntity"
		<< std::setw(valueWidth) << "Available Discounts\n";
	std::cout << std::string(120, '-') << "\n";

	while (std::getline(file, line)) {
		std::stringstream ss(line);
		std::string product, price, quantity, discount1, minimum1, discount2, minimum2, discount3, minimum3;

		//Read comma-separated values
		std::getline(ss, product, ',');
		std::getline(ss, price, ',');
		std::getline(ss, quantity, ',');
		std::getline(ss, discount1, ',');
		std::getline(ss, minimum1, ',');
		std::getline(ss, discount2, ',');
		std::getline(ss, minimum2, ',');
		std::getline(ss, discount3, ',');
		std::getline(ss, minimum3);


		//More menu display
		std::string discountText = discount1 + "% for " + minimum1 + " or more, " + discount2 + "% for " + minimum2 + " or more, " + discount3 + "% for " + minimum3 + " or more";

		std::cout << std::left
			<< std::setw(labelWidth) << product
			<< std::setw(valueWidth) << ("$" + price)
			<< std::setw(valueWidth) << quantity
			<< std::setw(valueWidth) << discountText << "\n\n";



	}

	//Prompt user
	std::cout << "Which Product Would you like?\n\n";
	std::getline(std::cin, selection);

	//Clear file to read it again
	file.clear();
	file.seekg(0);

	//Loop to check for users selection
	bool found = false;
	while (std::getline(file, line)) {
		if (line.find(selection, 0) == 0) {
			found = true;

			std::stringstream ss(line);
			std::string product, price, quantity, discount1, minimum1, discount2, minimum2, discount3, minimum3;

			std::getline(ss, product, ',');
			std::getline(ss, price, ',');
			std::getline(ss, quantity, ',');
			std::getline(ss, discount1, ',');
			std::getline(ss, minimum1, ',');
			std::getline(ss, discount2, ',');
			std::getline(ss, minimum2, ',');
			std::getline(ss, discount3, ',');
			std::getline(ss, minimum3);


			//Convert strings to doubles
			quantityDouble = std::stod(quantity);
			priceDouble = std::stod(price);
			discountDouble1 = std::stod(discount1);
			minimumDouble1 = std::stod(minimum1);
			discountDouble2 = std::stod(discount2);
			minimumDouble2 = std::stod(minimum2);
			discountDouble3 = std::stod(discount3);
			minimumDouble3 = std::stod(minimum3);


			//prompt user for quantity
			std::cout << "\n\nHow many " << product << " do you want? ";
			std::cin >> quantityPurchased;


			//loop to calculate discount
			while (quantityPurchased <= 0 || quantityPurchased > quantityDouble)
			{
				std::cout << "Sorry, only " << quantityDouble << " " << product << " are available. Please enter a smaller amount: ";
				std::cin >> quantityPurchased;
			}

			if (quantityPurchased >= minimumDouble3)
			{
				discountEarned = discountDouble3;
			}
			else if (quantityPurchased >= minimumDouble2) {
				discountEarned = discountDouble2;
			}
			else if (quantityPurchased >= minimumDouble1) {
				discountEarned = discountDouble1;
			}
			else
			{
				discountEarned = 0;
			}

			//Calculations
			cost = quantityPurchased * priceDouble;
			discountAmount = discountEarned / 100 * cost;
			subtotal = cost - discountAmount;
			taxAmount = subtotal * tax;
			total = subtotal + taxAmount;

			//Formatting display of receipt
			std::cout << std::fixed << std::setprecision(2);

			std::cout << "\n\nPRODUCT INVOICE\n";
			std::cout << "Payable To: Lamey Church Supplies\n";
			std::cout << product << "\n";
			std::cout << "Discount Earned: " << discountEarned << "%\n";
			std::cout << std::string(45, '-') << "\n";

			std::cout << std::left << std::setw(labelWidth) << "Quantity:"
				<< std::right << std::setw(valueWidth+5) << quantityPurchased << "\n";

			std::cout << std::left << std::setw(labelWidth) << "Price per Unit:"
				<< std::right << std::setw(valueWidth) << "$" << priceDouble << "\n";

			std::cout << std::string(45, '-') << "\n";

			std::cout << std::left << std::setw(labelWidth) << "Cost:"
				<< std::right << std::setw(valueWidth) << "$" << cost << "\n";

			std::cout << std::left << std::setw(labelWidth) << "Discount:"
				<< std::right << std::setw(valueWidth) << "$" << discountAmount << "\n";

			std::cout << std::string(45, '-') << "\n";

			std::cout << std::left << std::setw(labelWidth) << "Subtotal:"
				<< std::right << std::setw(valueWidth) << "$" << subtotal << "\n";

			std::cout << std::left << std::setw(labelWidth) << "Tax:"
				<< std::right << std::setw(valueWidth) << "$" << taxAmount << "\n";

			std::cout << std::string(45, '-') << "\n";

			std::cout << std::left << std::setw(labelWidth) << "Total:"
				<< std::right << std::setw(valueWidth) << "$" << total << "\n\n";

			break;
		}
	}

	//Error checking for users product input
	if (!found)
	{
		std::cout << "Error locating selected product, please try again.\n";
	}

		return 0;
	}
	
