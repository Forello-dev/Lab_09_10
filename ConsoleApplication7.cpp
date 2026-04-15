#include <iostream>
#include <string>
#include <fstream>

/*Определить структурный тип, описывающий расписание полетов самолетов (пункт
посадки, время отправления, время прибытия, время полета, стоимость билета, тип
рейса: чартер, транзит, стыковка). Заполнить структурный массив 20-ю записями.
Переписать из исходного массива в другой массив, информацию только о тех рейсах
пункт назначения, которых оканчивается сочетанием «инск» и рейс стыковочный.
Затем новый массив отсортировать по времени полета (рационально переставлять
все поля структуры разом). Вывести все данные по конкретному рейсу. Вывести 2
чартерных рейса, которые вылетают утром. Реализовать функцию изменения рейса.
В отдельный массив поместить все чартерные рейсы, стоимостью более N рублей.
Реализовать вывод отфильтрованных данных в виде оберточной функции.
Задание 1. Считать из текстового файла данные числового поля для вашей.
Например, исходный файл имеет 2 столбца: ФИО и пол (0 – мужской, 1 -
женский). Из файла считываются данные и если фамилия совпадает с
очередным элементом массива структур, то в поле pol записывается
соответствующее значение из файла.
Ivanov 0
Ivanova 1
Petrov 0
Sidorova 1
Makarkin 0
Задание 2. Сделать чтение / запись своей структуры в бинарный файл.
Оформить в виде подпрограмм.
*/
using namespace std;
const int SIZE = 20;
enum race_type { charter, transit, stykovka };
string typeToString(race_type type) {
	switch (type) {
	case race_type::charter: return "charter";
	case race_type::transit: return "transit";
	case race_type::stykovka: return "stykovka";
	}
}
struct tt {
	int hour;
	int minute;
};

struct flight {
	char posadka[20];
	tt begin_time;
	tt end_time;
	int flight_time;
	int ticket_cost;
	race_type type;
	char city[20];
} race[SIZE];


flight* init() {
	flight* flights = new flight[SIZE];
	flights[0] = { "Chelyabinsk", {10,0}, {11,0}, 1, 1000, charter };
	flights[1] = { "Moskva", {18,19}, {10,19}, 16, 5000, transit };
	flights[2] = { "Omsk", {19,10}, {17,10}, 22, 2500, stykovka };
	flights[3] = { "Kadymkar", {6,0}, {11,0}, 5, 3200, transit };
	flights[4] = { "Vorkuta", {9,0}, {15,0}, 6, 650, stykovka };
	flights[5] = { "Habarovsk", {19,30}, {9,30}, 14, 10000, charter };
	flights[6] = { "Birobijan", {12,30}, {13,30}, 1, 8800, charter };
	flights[7] = { "Minsk", {5,0}, {7,0}, 2, 6200, stykovka };
	flights[8] = { "Kiev", {16,30}, {18,30}, 2, 1500, transit };
	flights[9] = { "Budapest", {3,30}, {20,30}, 17, 12000, stykovka };
	flights[10] = { "Vindhoek", {6,30}, {23,30}, 17, 53600, transit };
	flights[11] = { "Magadan", {12,40}, {16,40}, 4, 6500, transit };
	flights[12] = { "Severomorsk", {10,50}, {13,50}, 3, 4200, charter };
	flights[13] = { "Oktyubinsk", {4,30}, {5,30}, 1, 4000, stykovka };
	flights[14] = { "Sevastopol", {15,40}, {18,40}, 3, 5700, transit };
	flights[15] = { "Ufa", {23,40}, {3,40}, 4, 3500, charter };
	flights[16] = { "Kazan", {7,30}, {10,30}, 3, 6600, stykovka };
	flights[17] = { "Ekaterinburg", {7,0}, {8,0}, 1, 2000, charter };
	flights[18] = { "Yuzhno-sakhalinsk", {8,30}, {18,30}, 10, 12000, stykovka };
	flights[19] = { "Sankt-peterburg", {10,15}, {13,15}, 3, 3300, transit };
	return flights;
}

bool checkinsk(flight w) {
	return (w.type == stykovka && (w.posadka[strlen(w.posadka) - 4] == 'i' && w.posadka[strlen(w.posadka) - 3] == 'n' && w.posadka[strlen(w.posadka) - 2] == 's' && w.posadka[strlen(w.posadka) - 1] == 'k'));
}

bool chartel(flight w) {
	return (w.type == charter && w.ticket_cost >= 5000);
}

void print(flight w, bool (*y) (flight)) {
	if (y(w)) {
		cout << w.posadka << " " << w.begin_time.hour << ":" << w.begin_time.minute << " " << w.end_time.hour << ":" << w.end_time.minute << " " << w.flight_time << " " << w.ticket_cost << " " << typeToString(w.type) << "\n";
	}
}

void swal(flight& w1, flight& w2) {
	flight zhopa = w1;
	w1 = w2;
	w2 = zhopa;
}
bool chekmor(flight w) {
	return (w.begin_time.hour >= 5 && w.end_time.hour <= 13 && w.type == charter);
}
bool time_filter(flight a, flight b) {
	return a.flight_time > b.flight_time;
}
flight* sorted(flight flights[], bool (*y) (flight, flight)) {
	for (int i = 0; i < SIZE; i++) {
		for (int j = SIZE - 1; j >= i; j--) {
			if (y(flights[i], flights[j])) {
				swal(flights[i], flights[j]);
			}
		}
	}
	return flights;
}

void writer(flight w[], string path) {
	ofstream out(path, ios::binary | ios::out);
	if (out.is_open()) {
		for (int i = 0; i < SIZE; i++) {
			out.write((char*)&w[i], sizeof(w[i]));
		}
	}
	else {
		cout << "file is not found" << "\n";
	}
	out.close();
}
int main() {
	int SIZE = 20;
	int count = 0, i = 0;
	struct flight w;
	flight* flights;
	flights = init();
	for (int i = 0; i < SIZE; i++) {
		print(flights[i], checkinsk);
	}
	flight* flightinsk = new flight[SIZE];
	flightinsk = sorted(flights, time_filter);
	for (int i = 0; i < SIZE; i++) {
		if (checkinsk(flightinsk[i])) {
			flightinsk[i] = flights[i];
		}
	}
	cout << "*****   insks\n";
	for (int i = 0; i < SIZE; i++) {
		print(flightinsk[i], checkinsk);
	}
	cout << "morning charters\n";
	while (i < 2) {
		print(flights[i], chekmor);
		i++;
	}
	flight* new_flights = new flight[SIZE];
	for (int i = 0; i < SIZE; i++) {
		if (chartel(flights[i]) == 1) {
			new_flights[i] = flights[i];
		}
	}
	cout << "charter with cost >= 5000:\n";
	for (int i = 0; i < SIZE; i++) {
		print(new_flights[i], chartel);
	}

	cout << "*************\n";
	ifstream fin;
	fin.open("Goroda.txt");
	if (fin.is_open()) {
		int u = 0;
			while (!fin.eof()) {
				fin >> flights[u].city;
				cout << flights[u].city << " " << flights[u].posadka << "\n";
				u++;
			}
		fin.close();
	}
	else {
		cout << "file is not found";
	}
	cout << "****writer*****" << "\n";
	writer(new_flights, "paa.txt");
	cout << "write succeeded";
}