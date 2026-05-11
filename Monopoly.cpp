#include<iostream>
#include<cstdlib>
#include<ctime>
#include<Windows.h>
#include<conio.h>
#include<string>
using namespace std;

void printBoard();
int generateRandomNumber();

int randomNumber;
int playerAPosition = 1; 
int playerBPosition = 1;
int playerAMoneyLeft = 14000; 
int playerBMoneyLeft = 14000; 
int moves = 0; 
int houseStatus[34];
int randomChancesOrCommunityChests; 
int VIPCardA = 0; 
int VIPCardB = 0; 
int discountFromChanceA = 0; 
int discountFromChanceB = 0; 
int price;

string AllProperties[35] = { "Void", "Go", "School", "College", "University", "Chance", "Cricket Stadium", "Park", "Cinema","Ship Yard","Hotel","Mansion","Villa","Clinic","Community Chest", "Free Space", "Car Wash","Farm","Amusement Park","Football Stadium", "Chance", "Shooting Range","Mall", "Resturant","Air Port", "Jail", "Laundry","Academy","Car Repair","Grid Station","Beach","Hospital", "Show Room","Golf Course", "Community Chest" };
int prices[35] = { 0,0,1000,1200,1500,0000,2000,1000,1100,3000,1000,1500, 1450,400, 0,0, 500, 1550, 1600, 2200, 0,2000, 3200, 700, 5000, 0, 300, 1000, 500, 1200, 5000, 1500, 1150, 2500,0 };
int propertyBoughtStatus[35];
int numberOfAllPropertiesOfA = 0; 
int numberOfAllPropertiesOfB = 0; 
int playerAStepsLeft = 33;
int playerBStepsLeft = 33;
int rent;
int totalPropertiesSold = 0;
int worthOfPlayerAProperties = 0;
int worthOfPlayerBProperties = 0;

string AllPropertiesofA[31];
string AllPropertiesofB[31];

char key;

void chances()
{
generateAgain:
	srand(time(0));
	randomChancesOrCommunityChests = rand() % 9; 

	if (randomChancesOrCommunityChests < 1 || randomChancesOrCommunityChests > 8)
	{
		goto	generateAgain;
	}

	if (randomChancesOrCommunityChests == 1)
	{
		cout << "\nAdvance to Go!";
		key = _getch();

		// change player A position to 1 and add 300 bonus for player A
		if (moves % 2 == 0)
		{
			playerAPosition = 1;
			playerAStepsLeft = 33;
			playerAMoneyLeft += 300;
			system("cls");
			printBoard();
			cout << "\n$300 bonus for completing one round!";
			key = _getch();
		}
		// change player B position to 1 and add 300 bonus for player B
		else
		{
			playerBPosition = 1;
			playerBStepsLeft = 33;
			playerBMoneyLeft += 300;
			system("cls");
			printBoard();
			cout << "\n$300 bonus for completing one round!";
			key = _getch();
		}
	}

	else if (randomChancesOrCommunityChests == 2)
	{
		cout << "\nGoto jail!";
		key = _getch();

		// (moves % 2 == 0) ? playerAPosition = 25 : playerBPosition = 25;

		if (moves % 2 == 0)
		{
			playerAPosition = 25;
		}
		else
		{
			playerBPosition = 25;
		}
	}

	else if (randomChancesOrCommunityChests == 3)
	{
		cout << "\nYou receive $200 from bank!";
		key = _getch();
		if (moves % 2 == 0)
		{
			playerAMoneyLeft += 200;
		}
		else
		{
			playerBMoneyLeft += 200;
		}
	}

	else if (randomChancesOrCommunityChests == 4)
	{
		int tax = 0;
		cout << "\nPay 10% tax for all the money you have!";
		key = _getch();
		if (moves % 2 == 0)
		{
			tax = playerAMoneyLeft * 0.1;
			playerAMoneyLeft -= tax;
			system("cls");
			printBoard();
		}
		else
		{
			tax = playerBMoneyLeft * 0.1;
			playerBMoneyLeft -= tax;
			system("cls");
			printBoard();
		}
		cout << "\nTax revieved ($" << tax << ")";
		key = _getch();
	}

	else if (randomChancesOrCommunityChests == 5)
	{
		cout << "\nPay $250 to the other player!";
		key = _getch();
		if (moves % 2 == 0)
		{
			playerAMoneyLeft -= 250;
			playerBMoneyLeft += 250;
		}
		else
		{
			playerBMoneyLeft -= 250;
			playerAMoneyLeft += 250;
		}
	}

	else if (randomChancesOrCommunityChests == 6)
	{
		cout << "\nGo 5 spaces ahead!";
		key = _getch();
		if (moves % 2 == 0)
		{
			playerAPosition += 5;
			playerAStepsLeft = 34 - playerAPosition;
		}
		else
		{
			playerBPosition += 5;
			playerBStepsLeft = 34 - playerBPosition;
		}
	}

	else if (randomChancesOrCommunityChests == 7)
	{
		// why  duplication?
		if (moves % 2 == 0)
		{
			cout << "\nYou have received the VIP card. Now you don`t need to pay for your bail ever!";
			key = _getch();
			VIPCardA = 1;
		}
		else
		{
			cout << "\nYou have received the VIP card. Now you don`t need to pay for your bail ever!";
			key = _getch();
			VIPCardB = 1;
		}
	}

	else if (randomChancesOrCommunityChests == 8)
	{
		cout << "\nYou will get a 10% discount on your next property buying!";
		key = _getch();
		if (moves % 2 == 0)
		{
			discountFromChanceA = 1;
		}
		else
		{
			discountFromChanceB = 1;
		}
	}
}

void communityChests()
{
generateAgainCommChest:
	srand(time(0));
	randomChancesOrCommunityChests = rand() % 8;
	if (randomChancesOrCommunityChests < 1 || randomChancesOrCommunityChests > 7)
	{
		goto	generateAgainCommChest;
	}

	if (randomChancesOrCommunityChests == 1)
	{
		cout << "\nYou win $100 bonus!";
		if (moves % 2 == 0)
		{
			playerAMoneyLeft += 100;
		}
		else
		{
			playerBMoneyLeft += 100;
		}
	}

	else if (randomChancesOrCommunityChests == 2)
	{
		cout << "\nPay income tax ($150)";
		if (moves % 2 == 0)
		{
			playerAMoneyLeft -= 150;
		}
		else
		{
			playerBMoneyLeft -= 150;
		}
	}

	else if (randomChancesOrCommunityChests == 3)
	{
		cout << "\nTake a trip to 'Air Port'";
		if (moves % 2 == 0)
		{
			playerAPosition = 24;
			playerAStepsLeft = 10; // calculate through subtraction
		}
		else
		{
			playerBPosition = 24;
			playerBStepsLeft = 10; // calculate through subtraction
		}
	}

	else if (randomChancesOrCommunityChests == 4)
	{
		cout << "\nCollect $50 from the other player!";
		if (moves % 2 == 0)
		{
			playerAMoneyLeft += 50;
			playerBMoneyLeft -= 50;
		}
		else
		{
			playerAMoneyLeft -= 50;
			playerBMoneyLeft += 50;
		}
	}

	else if (randomChancesOrCommunityChests == 5)
	{
		cout << "\nThis Community Chest is empty! Nothing happens!";
	}

	else if (randomChancesOrCommunityChests == 6)
	{
		cout << "\nPay service fee equal to the cube of the number you got! ($" << randomNumber * randomNumber * randomNumber << ")";
		if (moves % 2 == 0)
		{
			playerAMoneyLeft -= randomNumber * randomNumber * randomNumber;
		}
		else
		{
			playerBMoneyLeft -= randomNumber * randomNumber * randomNumber;
		}
	}

	else if (randomChancesOrCommunityChests == 7)
	{
		cout << "\nTake a trip to 'Ship Yard'";
		{
			if (moves % 2 == 0)
			{
				playerAPosition = 9;
				playerAStepsLeft = 25;
			}
			else
			{
				playerBPosition = 9;
				playerBStepsLeft = 25;
			}
		}
	}
}

int main()
{
	cout << "\n\t\t\t\t\t\t\t\t\t\t\t\tWelcome to Monopoly!";
	cout << "\nMaximise the window\nPress any key to begin the game!";
	_getch();
	system("cls");

	int left; 
	int aidsLeftForA = 2;
	int aidsLeftForB = 2;
	int houseRate = 0;

	for (int i = 0; i <= 34; i++)
	{
		propertyBoughtStatus[i] = i;
	}

	for (int i = 0; i <= 34; i++)
	{
		houseStatus[i] = i;
	}

	printBoard();

	while (totalPropertiesSold < 27)
	{
		if (moves % 2 == 0)
		{
		A:
			cout << "\nPlayer" << "\033[34m" << " A, " << "\033[0m" << "press any key to start (Q to quit)";
			key = _getch();
			if (key == 'Q' || key == 'q')
			{
			quit1:
				cout << "\nAre you sure you want to quit? (Y or N): ";
				key = _getch();
				if (key == 'N' || key == 'n')
				{
					system("cls");
					printBoard();
					goto A;
				}
				else if (key == 'Y' || key == 'y')
				{
					goto quited;
				}
				else
				{
					cout << "\nInvalid!"; Sleep(1000);
					system("cls");
					printBoard();
					goto quit1;
				}
			}
			randomNumber = generateRandomNumber();
			cout << "\nYour numbers is: ";
			Sleep(1000);
			cout << randomNumber;
			Sleep(1000);

			if (randomNumber > playerAStepsLeft)
			{
				left = randomNumber - playerAStepsLeft;
				playerAPosition = left;
				playerAStepsLeft = 34 - playerAPosition;
				playerAMoneyLeft += 300;
				system("cls");
				printBoard();
				cout << "\n$300 bonus for completing one round!";
				key = _getch();

				if (playerAPosition == 5)
				{
					system("cls");
					printBoard();
					goto chancesA;
				}

				if (playerAPosition == 1)
				{
					system("cls");
					moves++;
					printBoard();
					goto B;
				}

				if (propertyBoughtStatus[playerAPosition] == -1 || propertyBoughtStatus[playerAPosition] == -2)
				{
					system("cls");
					printBoard();
					goto alreadyBoughtA;
				}

				system("cls");
				printBoard();
				goto roundOfAcomplete;
			}
			else
			{
				playerAPosition += randomNumber;
				playerAStepsLeft -= randomNumber;
				system("cls");
				printBoard();
			}

		alreadyBoughtA:
			if (propertyBoughtStatus[playerAPosition] == -1)
			{
				cout << "\n" << "\033[32m" << AllProperties[playerAPosition] << "\033[0m" << " is already owned by you!";
				key = _getch();
				moves++;
				system("cls");
				printBoard();
				goto B;
			}
			else if (propertyBoughtStatus[playerAPosition] == -2)
			{

			rentA:
				cout << "\n" << "\033[32m" << AllProperties[playerAPosition] << "\033[0m" << " is already owned by player" << "\033[31m" << " B!" << "\033[0m"; Sleep(800);
				if (houseStatus[playerAPosition] == -2)
				{
					rent = prices[playerAPosition] * 0.15;
				}
				else
				{
					rent = prices[playerAPosition] * 0.10;
				}

				cout << "\nPress P to pay them rent of $" << rent;
				key = _getch();
				if (key == 'P' || key == 'p')
				{
					playerAMoneyLeft -= rent;
					playerBMoneyLeft += rent;
					moves++;
					system("cls");
					printBoard();
					goto B;
				}
				else
				{
					cout << "\nInvalid!"; Sleep(1000);
					system("cls");
					printBoard();
					goto rentA;
				}
			}

		chancesA:
			if (playerAPosition == 5 || playerAPosition == 20)
			{
				cout << "\nPress any key to view your chance";
				key = _getch();
				chances();
				if (randomChancesOrCommunityChests == 6)
				{
					if (propertyBoughtStatus[playerAPosition] == -1 || propertyBoughtStatus[playerAPosition] == -2)
					{
						system("cls");
						printBoard();
						goto alreadyBoughtA;
					}
					if (playerAPosition == 25)
					{
						playerAStepsLeft = 34 - playerAPosition;
						system("cls");
						printBoard();
						goto playerAInJail;
					}
					else
					{
						system("cls");
						printBoard();
						price = prices[playerAPosition];
						cout << "\nProperty is: " << "\033[32m" << AllProperties[playerAPosition] << "\033[0m";
						cout << "\nPrice is: " << "\033[35m" << "$" << price << "\033[0m";
						goto askAToBuy;
					}
				}
				if (randomChancesOrCommunityChests == 2)
				{
					if (playerAPosition == 25)
					{
						playerAStepsLeft = 34 - playerAPosition;
						system("cls");
						printBoard();
						goto playerAInJail;
					}
				}
				else
				{
					moves++;
					system("cls");
					printBoard();
					goto B;
				}
			}
		communityChestsA:
			if (playerAPosition == 14 || playerAPosition == 34)
			{
				cout << "\nPress any key to view your Community Chest!";
				key = _getch();
				communityChests();
				key = _getch();
				if (randomChancesOrCommunityChests == 3)
				{
					if (propertyBoughtStatus[playerAPosition] == -1 || propertyBoughtStatus[playerAPosition] == -2)
					{
						system("cls");
						printBoard();
						goto alreadyBoughtA;
					}
					else
					{
						system("cls");
						printBoard();
						goto roundOfAcomplete;
					}
				}
				if (randomChancesOrCommunityChests == 7)
				{
					if (propertyBoughtStatus[playerAPosition] == -1 || propertyBoughtStatus[playerAPosition] == -2)
					{
						system("cls");
						printBoard();
						goto alreadyBoughtA;
					}
					else
					{
						system("cls");
						printBoard();
						goto roundOfAcomplete;
					}
				}
				else
				{
					moves++;
					system("cls");
					printBoard();
					goto B;
				}
			}
			if (playerAPosition == 25)
			{
			playerAInJail:
				if (VIPCardA == 1)
				{
					cout << "\nYou are in jail!"; Sleep(800);
					cout << "\nYou have the VIP Card, you get a free bail!";
					key = _getch();
					moves++;
					system("cls");
					printBoard();
					goto B;
				}
				else
				{
					cout << "\nYou are in jail!\nFine of $200 for bail!";
					playerAMoneyLeft -= 200;
					key = _getch();
					moves++;
					system("cls");
					printBoard();
					goto B;
				}
			}

			if (playerAPosition == 15)
			{
				cout << "\n\nFree Space!";
				key = _getch();
				moves++;
				system("cls");
				printBoard();
			}

			else
			{
			roundOfAcomplete:
				cout << "\nProperty is: " << "\033[32m" << AllProperties[playerAPosition] << "\033[0m";
				if (discountFromChanceA == 1)
				{
					cout << "\nYou will get a 10% disount because of the chance!"; Sleep(800);
					price = prices[playerAPosition] - (prices[playerAPosition] * 0.1);
				}
				else
				{
					price = prices[playerAPosition];
				}
				cout << "\nPrice is: " << "\033[35m" << "$" << price << "\033[0m";
				if (playerAMoneyLeft < price)
				{
					cout << "\nYou don`t have enough money!";  Sleep(800);
					if (aidsLeftForA > 0)
					{
						cout << "\nPress F for financial aid (" << aidsLeftForA << " remaining)";
						key = _getch();
						if (key == 'F' || key == 'f')
						{
							aidsLeftForA--;
							playerAMoneyLeft += 2000;
							system("cls");
							printBoard();
							cout << "\n$2000 added to your account!";
							key = _getch();
							if (playerAMoneyLeft >= price)
							{
								system("cls");
								printBoard();
								goto	roundOfAcomplete;
							}
							else
							{
								cout << "\nStill not enough money for " << AllProperties[playerAPosition];
								key = _getch();
								moves++;
								system("cls");
								printBoard();
								goto B;
							}
						}
						else
						{
							goto aidNotNeededForA;
						}
					}
					else
					{
						key = _getch();
					aidNotNeededForA:
						moves++;
						system("cls");
						printBoard();
						goto B;
					}
				}
				else
				{
				askAToBuy:
					cout << "\nPress B to buy, C to continue";
					key = _getch();
					if (key == 'B' || key == 'b')
					{
						discountFromChanceA = 0;
						propertyBoughtStatus[playerAPosition] = -1;
						playerAMoneyLeft -= price;
						totalPropertiesSold++;
						numberOfAllPropertiesOfA++;
						worthOfPlayerAProperties += prices[playerAPosition];
						AllPropertiesofA[playerAPosition] = AllProperties[playerAPosition];
						system("cls");
						printBoard();
						cout << "\n" << "\033[32m" << AllProperties[playerAPosition] << "\033[0m" << " is now yours!";
						key = _getch();
						if (totalPropertiesSold > 26)
						{
							break;
							goto end;
						}
						houseRate = prices[playerAPosition] * 0.10;
						system("cls");
						printBoard();
						cout << "\nPress H to build a house here for $" << houseRate << " (increases the rent by 5%), anyother key to ignore";
						key = _getch();
						if (key == 'H' || key == 'h')
						{
							if (playerAMoneyLeft >= houseRate)
							{
								houseStatus[playerAPosition] = -1;
								playerAMoneyLeft -= houseRate;
								system("cls");
								moves++;
								printBoard();
								goto B;
							}
							else
							{
								cout << "\nNot enough money!";
								key = _getch();
								system("cls");
								moves++;
								printBoard();
								goto B;
							}
						}
						else
						{
							system("cls");
							moves++;
							printBoard();
							goto B;
						}

						moves++;
						system("cls");
						printBoard();
						goto B;
					}
					else if (key == 'C' || key == 'c')
					{
						moves++;
						system("cls");
						printBoard();
						goto B;
					}
					else
					{
						cout << "\nInvalid!"; Sleep(800);
						system("cls");
						printBoard();
						cout << "\nProperty is: " << "\033[32m" << AllProperties[playerAPosition] << "\033[0m";
						cout << "\nPrice is: " << "\033[35m" << "$" << price << "\033[0m";
						goto askAToBuy;
					}
				}
			}

		}//moves%2==0

		else
		{
		B:
			cout << "\nPlayer" << "\033[31m" << " B, " << "\033[0m" << "press any key to start (Q to quit)";
			key = _getch();
			if (key == 'Q' || key == 'q')
			{
			quit2:
				cout << "\nAre you sure you want to quit? (Y or N): ";
				key = _getch();
				if (key == 'N' || key == 'n')
				{
					system("cls");
					printBoard();
					goto B;
				}
				else if (key == 'Y' || key == 'y')
				{
					goto quited;
				}
				else
				{
					cout << "\nInvalid!"; Sleep(1000);
					system("cls");
					printBoard();
					goto quit2;
				}
			}
			randomNumber = generateRandomNumber();
			cout << "\nYour numbers is: ";
			Sleep(1000);
			cout << randomNumber;
			Sleep(1000);
			if (randomNumber > playerBStepsLeft)
			{
				left = randomNumber - playerBStepsLeft;
				playerBPosition = left;
				playerBStepsLeft = 34 - playerBPosition;
				playerBMoneyLeft += 300;
				system("cls");
				printBoard();
				cout << "\n$300 bonus for completing one round!";
				key = _getch();
				if (playerBPosition == 5)
				{
					system("cls");
					printBoard();
					goto chancesB;
				}
				if (playerBPosition == 1)
				{
					system("cls");
					moves++;
					printBoard();
					goto A;
				}
				if (propertyBoughtStatus[playerBPosition] == -1 || propertyBoughtStatus[playerBPosition] == -2)
				{
					system("cls");
					printBoard();
					goto alreadyBoughtB;
				}
				system("cls");
				printBoard();
				goto roundOfBcomplete;
			}
			else
			{
				playerBPosition += randomNumber;
				playerBStepsLeft -= randomNumber;
				system("cls");
				printBoard();
			}

		alreadyBoughtB:
			if (propertyBoughtStatus[playerBPosition] == -2)
			{
				cout << "\n" << "\033[32m" << AllProperties[playerBPosition] << "\033[0m" << " is already owned by you!";
				key = _getch();
				moves++;
				system("cls");
				printBoard();
				goto A;
			}
			if (propertyBoughtStatus[playerBPosition] == -1)
			{
			rentB:
				cout << "\n" << "\033[32m" << AllProperties[playerBPosition] << "\033[0m" << " is already owned by player" << "\033[34m" << " A!" << "\033[0m"; Sleep(800);
				if (houseStatus[playerBPosition] == -1)
				{
					rent = prices[playerBPosition] * 0.15;
				}
				else
				{
					rent = prices[playerBPosition] * 0.10;
				}
				cout << "\nPress P to pay them rent of $" << rent;
				key = _getch();
				if (key == 'P' || key == 'p')
				{
					playerBMoneyLeft -= rent;
					playerAMoneyLeft += rent;
					moves++;
					system("cls");
					printBoard();
					goto A;
				}
				else
				{
					cout << "\nInvalid!"; Sleep(1000);
					system("cls");
					printBoard();
					goto rentB;
				}
			}
		chancesB:
			if (playerBPosition == 5 || playerBPosition == 20)
			{
				cout << "\nPress any key to view your chance";
				key = _getch();
				chances();
				if (randomChancesOrCommunityChests == 6)
				{
					if (propertyBoughtStatus[playerBPosition] == -1 || propertyBoughtStatus[playerBPosition] == -2)
					{
						system("cls");
						printBoard();
						goto alreadyBoughtB;
					}
					if (playerBPosition == 25)
					{
						playerBStepsLeft = 34 - playerBPosition;
						system("cls");
						printBoard();
						goto playerBInJail;
					}
					else
					{
						system("cls");
						printBoard();
						price = prices[playerBPosition];
						cout << "\nProperty is: " << "\033[32m" << AllProperties[playerBPosition] << "\033[0m";
						cout << "\nPrice is: " << "\033[35m" << "$" << price << "\033[0m";
						goto askBToBuy;
					}
				}
				if (randomChancesOrCommunityChests == 2)
				{
					if (playerBPosition == 25)
					{
						playerBStepsLeft = 34 - playerBPosition;
						system("cls");
						printBoard();
						goto playerBInJail;
					}
				}
				else
				{
					moves++;
					system("cls");
					printBoard();
					goto A;
				}
			}
		communityChestsB:
			if (playerBPosition == 14 || playerBPosition == 34)
			{
				cout << "\nPress any key to view your Community Chest!";
				key = _getch();
				communityChests();
				key = _getch();
				if (randomChancesOrCommunityChests == 3)
				{
					if (propertyBoughtStatus[playerBPosition] == -1 || propertyBoughtStatus[playerBPosition] == -2)
					{
						system("cls");
						printBoard();
						goto alreadyBoughtB;
					}
					else
					{
						system("cls");
						printBoard();
						goto roundOfBcomplete;
					}
				}
				if (randomChancesOrCommunityChests == 7)
				{
					if (propertyBoughtStatus[playerBPosition] == -1 || propertyBoughtStatus[playerBPosition] == -2)
					{
						system("cls");
						printBoard();
						goto alreadyBoughtB;
					}
					else
					{
						system("cls");
						printBoard();
						goto roundOfBcomplete;
					}
				}
				else
				{
					moves++;
					system("cls");
					printBoard();
					goto A;
				}

			}
			if (playerBPosition == 25)
			{
			playerBInJail:
				if (VIPCardB == 1)
				{
					cout << "\nYou are in jail!"; Sleep(800);
					cout << "\nYou have the VIP Card, you get a free bail!";
					key = _getch();
					moves++;
					system("cls");
					printBoard();
					goto A;
				}
				else
				{
					cout << "\nYou are in jail!\nFine of $200 for bail!";
					playerBMoneyLeft -= 200;
					key = _getch();
					moves++;
					system("cls");
					printBoard();
					goto A;
				}
			}

			if (playerBPosition == 15)
			{
				cout << "\n\nFree Space!";
				key = _getch();
				moves++;
				system("cls");
				printBoard();
			}
			else
			{
			roundOfBcomplete:
				cout << "\nProperty is: " << "\033[32m" << AllProperties[playerBPosition] << "\033[0m";
				if (discountFromChanceB == 1)
				{
					price = prices[playerBPosition] - (prices[playerBPosition] * 0.1);
					cout << "\nYou will get a 10% discount because of the chance!"; Sleep(800);
				}
				else
				{
					price = prices[playerBPosition];
				}
				cout << "\nPrice is: " << "\033[35m" << "$" << price << "\033[0m";
				if (playerBMoneyLeft < price)
				{
					cout << "\nYou don`t have enough money!"; Sleep(800);
					if (aidsLeftForB > 0)
					{
						cout << "\nPress F for financial aid (" << aidsLeftForB << " remaining)";
						key = _getch();
						if (key == 'F' || key == 'f')
						{
							aidsLeftForB--;
							playerBMoneyLeft += 2000;
							system("cls");
							printBoard();
							cout << "\n$2000 added to your account!";
							key = _getch();
							if (playerBMoneyLeft >= price)
							{
								system("cls");
								printBoard();
								goto roundOfBcomplete;
							}
							else
							{
								cout << "\nStil not enough money for " << AllProperties[playerBPosition];
								key = _getch();
								moves++;
								system("cls");
								printBoard();
								goto A;
							}
						}
						else
						{
							goto aidNotNeededForB;
						}

					}
					else
					{
						key = _getch();
					aidNotNeededForB:
						system("cls");
						moves++;
						printBoard();
						goto A;
					}
					moves++;
					system("cls");
					printBoard();
					goto A;
				}
				else
				{
				askBToBuy:
					cout << "\nPress B to buy, C to continue";
					key = _getch();
					if (key == 'B' || key == 'b')
					{
						discountFromChanceB = 0;
						propertyBoughtStatus[playerBPosition] = -2;
						playerBMoneyLeft -= price;
						totalPropertiesSold++;
						worthOfPlayerBProperties += prices[playerBPosition];
						numberOfAllPropertiesOfB++;
						AllPropertiesofB[playerBPosition] = AllProperties[playerBPosition];
						system("cls");
						printBoard();
						cout << "\n" << "\033[32m" << AllProperties[playerBPosition] << "\033[0m" << " is now yours!";
						key = _getch();
						if (totalPropertiesSold > 26)
						{
							break;
							goto end;
						}
						houseRate = prices[playerBPosition] * 0.10;
						system("cls");
						printBoard();
						cout << "\nPress H to build a house here for $" << houseRate << " (increases rent by 5%), anyother key to ignore";
						key = _getch();
						if (key == 'H' || key == 'h')
						{
							if (playerBMoneyLeft >= houseRate)
							{
								houseStatus[playerBPosition] = -2;
								playerBMoneyLeft -= houseRate;
								system("cls");
								moves++;
								printBoard();
								goto A;
							}
							else
							{
								cout << "\nNot enough money!";
								key = _getch();
								system("cls");
								moves++;
								printBoard();
								goto A;
							}
						}
						else
						{
							system("cls");
							moves++;
							printBoard();
							goto A;
						}
						moves++;
						system("cls");
						printBoard();
						goto A;
					}
					else if (key == 'C' || key == 'c')
					{
						moves++;
						system("cls");
						printBoard();
						goto A;
					}
					else
					{
						cout << "\nInvalid!";
						Sleep(800);
						system("cls");
						printBoard();
						cout << "\nProperty is: " << "\033[32m" << AllProperties[playerBPosition] << "\033[0m";
						cout << "\nPrice is: " << "\033[35m" << "$" << price << "\033[0m";
						goto askBToBuy;
					}
				}
			}
		}
	}//while
end:
	system("cls");
	printBoard();
	cout << "\n\nAll properties have been sold!"; Sleep(1000);
notEqual:
	cout << "\nPlayer " << "\033[34m" << "A " << "\033[0m" << "has " << numberOfAllPropertiesOfA << " properties"; Sleep(800);
	cout << "\nPlayer " << "\033[31m" << "B " << "\033[0m" << "has " << numberOfAllPropertiesOfB << " properties"; Sleep(800);

	if (numberOfAllPropertiesOfA > numberOfAllPropertiesOfB)
	{
		cout << "\n\nPlayer" << "\033[34m" << " A " << "\033[0m" << "wins!\n";
		key = _getch();
		exit(0);
	}
	else
	{
		cout << "\n\nPlayer" << "\033[31m" << " B " << "\033[0m" << "wins!\n";
		key = _getch();
		exit(0);
	}
quited:
	system("cls");
	printBoard();
	if (moves % 2 == 0)
	{
		cout << "\n\nPlayer" << "\033[34m" << " A " << "\033[0m" << "quited\n"; Sleep(800);
	}
	else
	{
		cout << "\n\nPlayer" << "\033[31m" << " B " << "\033[0m" << "quited\n"; Sleep(800);
	}
	if (numberOfAllPropertiesOfA != numberOfAllPropertiesOfB)
	{
		goto notEqual;
	}
	else
	{
		cout << "\nBoth players own " << numberOfAllPropertiesOfB << " properties"; Sleep(800);
		cout << "\nPlayer" << "\033[34m" << " A " << "\033[0m" << "properties worth is: $" << worthOfPlayerAProperties;
		cout << "\nPlayer" << "\033[31m" << " B " << "\033[0m" << "properties worth is: $" << worthOfPlayerBProperties; Sleep(800);
		if (worthOfPlayerAProperties > worthOfPlayerBProperties)
		{
			cout << "\n\nPlayer" << "\033[34m" << " A " << "\033[0m" << "wins!\n"; Sleep(800);
			key = _getch();
			exit(0);
		}
		else if (worthOfPlayerAProperties < worthOfPlayerBProperties)
		{
			cout << "\n\nPlayer" << "\033[31m" << " B " << "\033[0m" << "wins!\n"; Sleep(800);
			key = _getch();
			exit(0);
		}
		else
		{
			cout << "\n\nDraw!\n";
			key = _getch();
			exit(0);
		}
	}
}//main

void printBoard()
{
	int numbers[35];
	cout << "Player" << "\033[34m" << " A " << "\033[0m" << "remaining money: $" << playerAMoneyLeft;
	cout << "\nPlayer" << "\033[31m" << " B " << "\033[0m" << "remaining money: $" << playerBMoneyLeft << "\n\n";

	for (int i = 1; i <= 34; i++)
	{
		numbers[i] = i;
	}

	for (int i = 1; i <= 34; i++)
	{
		if (i != 1 && i != 5 && i != 14 && i != 20 && i != 25 && i != 34 && i != 15)
		{
			cout << "\033[35m" << "($" << prices[i] << ")" << "\033[0m" << "\t\t";
		}
		else
		{
			cout << "\t\t";
		}
		cout << "\033[31m" << numbers[i] << "\033[0m";
		cout << "\b\b";

		if (i == playerAPosition)
		{
			cout << "\033[34m" << " A " << "\033[0m";
		}
		if (i == playerBPosition)
		{
			cout << "\033[31m" << " B " << "\033[0m";
		}

		for (int j = 1; j <= 34; j++)
		{
			if (i == j)
			{
				if (i < 10)
					cout << " ";

				if (i == 1 || i == 5 || i == 14 || i == 15 || i == 20 || i == 25 || i == 34)
				{
					cout << "\033[33m" << AllProperties[i] << "\033[0m";
				}
				else if (propertyBoughtStatus[i] == -1)
				{
					cout << "\033[34m" << AllProperties[i] << "\033[0m";
				}
				else if (propertyBoughtStatus[i] == -2)
				{
					cout << "\033[31m" << AllProperties[i] << "\033[0m";
				}
				else
				{
					cout << "\033[32m" << AllProperties[i] << "\033[0m";
				}
				if (houseStatus[i] == -1)
				{
					cout << "\033[34m" << " l^l " << "\033[0m";
				}
				if (houseStatus[i] == -2)
				{
					cout << "\033[31m" << " l^l " << "\033[0m";
				}
				cout << "\n";
			}
		}
	}
}

int generateRandomNumber()
{
again:
	srand(time(0));
	randomNumber = rand() % 7;
	if (randomNumber == 0)
	{
		goto again;
	}
	return randomNumber;
}
