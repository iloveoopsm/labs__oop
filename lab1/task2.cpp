#include <iostream>
#include <string>
#include <vector>

using namespace std;

enum BookType {
	Fiction,
	Technical
};
class Book {
private:
	string author;
	string title;
	BookType type;

public:
	Book(string a, string t, BookType tp) {
		if (a == "" || t == "") {
			cout << "ошибка: пустые поля" << endl;
		}
		this->author = a;
		this->title = t;
		this->type = tp;
	}

	BookType getType() const {
		return this->type;
	}	

	void print() const {
		string s = (this->type == Fiction) ? "Художественная" : "Техническая";
		cout << this->author << " - " << this->title << " [" << s << "]" << endl;
	}
};

void count_switch(const vector<Book>& lib) {
	int c1 = 0;
	int c2 = 0;
	for (size_t i = 0; i < lib.size(); i++) {
		switch (lib[i].getType()) {
		case Fiction:
			c1++;
			break;
		case Technical:
			c2++;
			break;
		}
	}
	cout << "\nсо switch:" << endl;
	cout << "Художественные: " << c1 << endl;
	cout << "Технические: " << c2 << endl;
}

void count(const vector<Book>& lib) {
	int c1 = 0;
	int c2 = 0;

	for (size_t i = 0; i < lib.size(); i++) {
		if (lib[i].getType() == Fiction) {
			c1++;
		} else {
			c2++;
		}
	}

	cout << "\nбез switch:" << endl;
	cout << "художественные: " << c1 << endl;
	cout << "технические: " << c2 << endl;
}

int main() {
	vector<Book> lib;

	lib.push_back(Book("Лев Толстой", "Война и мир", Fiction));
	lib.push_back(Book("Бьёрн Страуструп", "Язык программирования C++", Technical));
	lib.push_back(Book("Фёдор Достоевский", "Преступление и наказание", Fiction));
	lib.push_back(Book("Роберт Мартин", "Чистый код", Technical));
	lib.push_back(Book("Александр Пушкин", "Капитанская дочка", Fiction));

	cout << "все книги: " << endl;
	for (size_t i = 0; i < lib.size(); i++) {
		lib[i].print();
	}

	count_switch(lib);
	count(lib);

	return 0;
}