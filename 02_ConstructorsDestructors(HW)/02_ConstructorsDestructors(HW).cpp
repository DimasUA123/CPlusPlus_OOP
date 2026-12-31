#include <iostream>
#include <windows.h> 
#include <fstream>
#include <string>
using namespace std;


// Завдання 1

/*
void gotoxy(int x, int y)
{
	COORD coordinate;
	coordinate.X = x;
	coordinate.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coordinate);
}

struct Coord
{
	int x;
	int y;
};

class My_Rectangle
{
private:
	int width;
	int height;
	char symb;
	Coord cord;

public:
	My_Rectangle()
	{
		this->width = 0;
		this->height = 0;
		this->symb = '*';
		this->cord = { 0, 0 };
	}
	My_Rectangle(int size)
	{
		if (size > 0)
		{
			this->width = size;
			this->height = size;
		}
		else
		{
			this->width = 0;
			this->height = 0;
		}
		this->symb = '*';
		this->cord = { 0, 0 };
	}
	My_Rectangle(int width, int height)
	{
		if (width > 0 && height > 0)
		{
			this->width = width;
			this->height = height;
		}
		else
		{
			this->width = 0;
			this->height = 0;
		}
		this->symb = '*';
		this->cord = { 0, 0 };
	}
	void PrintRect() 
	{
		if (this->width <= 0 || this->height <= 0 || this->cord.x < 0 || this->cord.y < 0)
			return;
		for (int i = 0; i < this->height; i++)
		{
			gotoxy(this->cord.x, this->cord.y + i);
			for (int j = 0; j < this->width; j++)
			{
				cout << this->symb << " ";
			}
		}
	}


	void setSize(int width, int height)
	{
		if (height <= 0 || width <= 0)
			return;
		this->height = height;
		this->width = width;
	}
	void setCoord(int x, int y)
	{
		if (x < 0 || y < 0)
			return;
		this->cord.x = x;
		this->cord.y = y;
	}
	void moveCoord(int x, int y)
	{
		if (this->cord.x + x < 0 || this->cord.y + y < 0)
			return;
		this->cord.x += x;
		this->cord.y += y;
	}
	void setSymb(char symb)
	{
		this->symb = symb;
	}
};


int main()
{
	My_Rectangle rect(5);
	rect.PrintRect();
	
	rect.setCoord(40, 0);	 // set coord
	rect.PrintRect();

	rect.setCoord(10, 10);   // set coord
	rect.PrintRect();

	rect.moveCoord(20, 0);   // move coord
	rect.PrintRect();

	rect.setCoord(20, 20);
	rect.setSize(10, 5);     // set size
	rect.setSymb('#');		 // set symb
	rect.PrintRect();

	rect.setSize(-3, 5);     // not correct size
	rect.PrintRect();
}
*/



// Завдання 2

/*
class Student
{
private:
	string name;
	int age;
	int* marks;
	int countMarks;
	float average;

	float SetAverageMark()
	{
		if (countMarks == 0)
			return 0.0f;

		float summa = 0;
		for (int i = 0; i < countMarks; i++)
		{
			summa += marks[i];
		}
		average = summa / countMarks;
	}
public:
	Student()
	{
		name = "no name";
		this->age = 0;
		marks = nullptr;
		countMarks = 0;
		average = 0;
	}
	Student(string name, int age)
	{
		this->name = name;
		this->age = age;
		marks = nullptr;
		countMarks = 0;
		average = 0;
	}
	void Print()
	{
		cout << "\nStudent Info: " << endl;
		cout << "Name : " << name << endl;
		cout << "Age : " << age << endl;
		cout << "Average mark : " << SetAverageMark() << endl;
		cout << "Count of marks : " << countMarks << endl;
		cout << "Marks : ";
		for (int i = 0; i < countMarks; i++)
		{
			cout << marks[i] << " ";
		}
		cout << endl;
	}
	void addMark(int mark)
	{
		int* temp = new int[countMarks + 1];
		for (int i = 0; i < countMarks; i++)
		{
			temp[i] = marks[i];
		}
		temp[countMarks] = mark;
		delete[]marks;
		marks = temp;
		countMarks++;
		SetAverageMark();
	}

	void SaveToFile()
	{
		ofstream f_out("File.txt");
		if (f_out.is_open()) {
			f_out << name << ";";
			f_out << age << ";";
			f_out << countMarks << ";";
			for (int i = 0; i < countMarks; i++)
			{
				f_out << marks[i] << ",";
			}
			f_out << average << "|";
		f_out.close();
		}
		else
			cout << "File not exist" << endl;
	}
	void FillFromFile(string name, int age, int marks[], int countMarks, float average)
	{
		this->name = name;
		this->age = age;
		this->countMarks = countMarks;
		this->average = average;

		delete[] this->marks;
		this->marks = new int[countMarks];
		for (int i = 0; i < countMarks; i++)
		{
			this->marks[i] = marks[i];
		}
	}
	void ReadFromFile()
	{
		ifstream f_in("File.txt");
		if (!f_in.is_open())
		{
			cout << "Failed to open file!" << endl;
			return;
		}

		string buff_name, buff_age, buff_countMarks, buff_average, strMark;

		getline(f_in, buff_name, ';');
		getline(f_in, buff_age, ';');
		getline(f_in, buff_countMarks, ';');

		int age = stoi(buff_age);
		int countMarks = stoi(buff_countMarks);


		int* marks = new int[countMarks];

		for (int i = 0; i < countMarks; i++)
		{
			getline(f_in, strMark, ',');
			marks[i] = stoi(strMark);
		}

		getline(f_in, buff_average, '|');
		float average = stof(buff_average);

		FillFromFile(buff_name, age, marks, countMarks, average);
		delete[]marks;
		f_in.close();
	}

	~Student()
	{
		delete[] marks;
	}
};

int main() {
	Student st1("Dima", 19);
	st1.addMark(12);
	st1.addMark(11);
	st1.addMark(9);

	st1.Print();
	st1.SaveToFile();

	Student s2;
	s2.ReadFromFile();
	s2.Print();
}
*/