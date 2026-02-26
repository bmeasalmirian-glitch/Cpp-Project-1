using namespace std;
#include <iostream>
#include <conio.h>
#include <Windows.h>
#include <ctime>
#include <string>
#include <vector>
struct Date { // General structure of the day
	int Day;
	int Month;
	int Year;
};

enum struct NameDisease {//Collection of disease names
	Canser = 1,
	Diabet,
	Heart,
	Brain,
	Stomach
};
enum struct DrugInterference { //Types of classification
	cat1 = 1,
	cat2,
	cat3
};
struct NameD {
	string Drug1;
	string Drug2;
	string Drug3;
};
struct Med {//Drug information
	NameD NameDrug;
	DrugInterference Interference;
	Date Productione;
};
struct Patient {//Patient information
	string Name;
	string Mellcode;
	NameDisease Disease;
	vector<Med> Medicine;
};
/////////////////////////////////////////////////////////////////////////////////////////////////////////
string GetDisease(int n) {//Getting the disease type by number and converting it to a string
	Patient p;
	switch (n) {
	case 1:
		p.Disease = NameDisease::Canser;
		return "Cancer";
	case 2:
		p.Disease = NameDisease::Diabet;
		return "Diabet";
	case 3:
		p.Disease = NameDisease::Heart;
		return "Heart";
	case 4:
		p.Disease = NameDisease::Brain;
		return "Brain";
	case 5:
		p.Disease = NameDisease::Stomach;
		return "Stomach";
	}

}
string GetInterference(int n) {//Get the ranking by number and convert it to a string
	Med m;
	switch (n) {
	case 1:
		m.Interference = DrugInterference::cat1;
		return "CAT1!";
	case 2:
		m.Interference = DrugInterference::cat2;
		return "CAT2!";
	case 3:
		m.Interference = DrugInterference::cat3;
		return "CAT3!";
	}
}
Date GetDate() {//Get today's date from the system
	time_t now = time(0);
	struct tm local_time;

	localtime_s(&local_time, &now);
	Date today;

	today.Year = 1900 + local_time.tm_year;
	today.Month = local_time.tm_mday;
	today.Day = 1 + local_time.tm_mon;
	Patient p;
	cout << "todays history: " << today.Day << "/" << today.Month << "/" << today.Year << endl;
	return today;
}
void ExpirationDrug(Date today) {//Expiration calculation
	Date m;
	cin >> m.Day;
	cout << "/";
	cin >> m.Month;
	cout << "/";
	cin >> m.Year;
	if (m.Year + 2 < today.Year) {
		cout << "Not Expire!\n";
	}
	else if (m.Year + 2 == today.Year) {
		if (m.Month < today.Month) {
			cout << "Not Expire!\n";
		}
		else if (m.Month == today.Month && m.Day < today.Day) {
			cout << "Not Expire\n";
		}
		else if (m.Year + 2 > today.Year) {
			cout << "Expire!\n";
		}
	}
}
void Rankingcomparison(int h, int d, int s) {//Classification error check
	if (s == d) {
		cout << "The first and second drugs are from the same classification and interfere with each other!";
	}
	else if (s == h) {
		cout << "The first and third drugs are from the same classification and interfere with each other!";
	}
	else if (h == d) {
		cout << "The second and third drugs are from the same classification and interfere with each other!";
	}
	else if (s == d && d == h) {
		cout << "All three drugs are from the same class and interact!";
	}
	else cout << "every thing is ok";
}

void GetDrug() {//Receive the type of medicine and its information from the user
	Date today = GetDate();
	system("cls");
	Patient p;
	Med med;
	string c, f, g;
	NameD N;
	cout << "Please enter first drug :" << endl;
	getline(cin, med.NameDrug.Drug1);
	cout << "Please enter your Drugs category :" << endl;
	c = _getch();
	int s = stoi(c);
	if (0 < s && s <= 3) {
		cout << "your Drugs category :" << GetInterference(s) << endl;
	}
	else {
		cout << "Error";
		exit(1);
	}
	cout << "Please enter date of production of the first drug: " << endl;
	ExpirationDrug(today);
	Sleep(2000);
	system("cls");

	cin.ignore();
	cout << "Please enter secound drug :" << endl;
	getline(cin, med.NameDrug.Drug2);
	cout << "\nPlease enter your Drugs category :" << endl;
	f = _getch();
	int d = stoi(f);
	if (0 < d && d <= 3) {
		cout << "your Drugs category :" << GetInterference(d) << endl;
	}
	else {
		cout << "Error";
		exit(1);
	}
	cout << "Please enter date of production of the secound drug: " << endl;
	ExpirationDrug(today);
	Sleep(2000);
	system("cls");

	cin.ignore();
	cout << "Please enter third drug :" << endl;
	getline(cin, med.NameDrug.Drug3);
	cout << "Please enter your Drugs category :" << endl;
	g = _getch();
	int h = stoi(g);
	if (0 < h && h <= 3) {
		cout << "your Drugs category :" << GetInterference(h) << endl;
	}
	else {
		cout << "Error";
		exit(1);
	}
	cout << "Please enter date of production of the third drug: " << endl;
	ExpirationDrug(today);
	Sleep(2000);
	system("cls");
	Rankingcomparison(h, s, d);

}
//////////////////////////////////////////////////////////////////////////////////////////////////////////
void main() {
	Patient p;
	Med med;
	Date today = GetDate();
	system("cls");
	string ch, c, f, g;
	cout << "Please enter National ID:" << endl;
	getline(cin, p.Mellcode);
	Sleep(1000);
	system("cls");
	cout << "\nPlease enter name:" << endl;
	getline(cin, p.Name);
	Sleep(1000);
	system("cls");
	cout << "\nEnter Disease type (1:Canser ,2:Diabet,3:Heart,4:Brain,5:Stomach):" << endl;
	ch = _getch();
	int b = stoi(ch);
	if (0 <= b || b <= 5) {
		cout << "Disease selected :" << GetDisease(b) << endl;
	}
	else {
		cout << "Error";
		exit(0);
	}
	Sleep(1000);
	system("cls");
	GetDrug();
	_getch();
}