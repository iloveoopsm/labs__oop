#include <iostream>
#include <string>
#include <limits>

using namespace std;

class Publication {
protected:
	string title;
	float price;

public:
	virtual ~Publication() = default;

	virtual void getdata() {
		cout << "Введите название: ";
		cin >> ws;
		getline(cin, title);
		cout << "Введите цену: ";
		while (!(cin >> price)) {
			cout << "Ошибка! Введите число для цены: ";
			cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}

	virtual void putdata() const {
		cout << "Название: " << title << endl;
		cout << "Цена: " << price << endl;
	}
};

class Sales {
protected:
	float salesValues[3];

public:
	virtual ~Sales() = default; 

	virtual void getdata() {
		cout << "Введите продажи за последние 3 месяца:" << endl;
		for (int i = 0; i < 3; i++) {
			cout << "Месяц " << i + 1 << ": ";
			while (!(cin >> salesValues[i])) {
			cout << "Ошибка! Введите число: ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}
}

	virtual void putdata() const {
		cout << "Продажи по месяцам: ";
		for (int i = 0; i < 3; i++) {
			cout << salesValues[i] << (i < 2 ? ", " : "");
		}
		cout << endl;
	}
};

class Book : public Publication, public Sales {
private:
	int pageCount;

public:
	void getdata() override {
		Publication::getdata();
		cout << "Введите количество страниц: ";
		while (!(cin >> pageCount)) {
			cout << "Ошибка! Введите целое число страниц: ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		Sales::getdata();
	}

void putdata() const override {
	Publication::putdata();
	cout << "Количество страниц: " << pageCount << endl;
	Sales::putdata();
	}
};

class Type : public Publication, public Sales {
private:
	float recordingMinutes;

public:
	void getdata() override {
		Publication::getdata();
		cout << "Введите время записи в минутах: ";
		while (!(cin >> recordingMinutes)) {
			cout << "Ошибка! Введите число: ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		Sales::getdata();
	}

	void putdata() const override {
		Publication::putdata();
		cout << "Время записи (мин): " << recordingMinutes << endl;
		Sales::putdata();
	}
};

int main() {
	cout << "> Ввод данных для книги" << endl;
	Book b;
	b.getdata();

	cout << "\n> Ввод данных для аудиокниги" << endl;
	Type a;
	a.getdata();

	cout << "\n> Информация о книге" << endl;
	a.putdata();

	cout << "\n> Информация об аудиокниге" << endl;
	a.putdata();

	return 0;
}