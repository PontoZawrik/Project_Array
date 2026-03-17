#include <iostream>
#include <Windows.h>

using namespace std;

int getRandomInt(int min, int max) {
	if (min > max) {
		max += min;
		min = max - min;
		max -= min;
	}

	return min + rand() % (max - min + 1);
}

template <typename T>
class Array {
private:
	size_t capacity;
	size_t size;
	T* data;

	void reallocate(size_t newCap) {
		T* newData = new T[newCap];
		for (size_t i = 0; i < size; i++) {
			newData[i] = data[i];
		}

		delete[] data;
		data = newData;
		capacity = newCap;
	}

public:
	Array() : capacity(0), size(0), data(NULL) {}

	Array(const Array& arr) {
		capacity = arr.capacity;
		size = arr.size;

		data = new T[capacity];
		for (size_t i = 0; i < size; i++) {
			data[i] = arr.data[i];
		}
	}

	Array(Array&& arr) noexcept {
		data = arr.data;
		capacity = arr.capacity;
		size = arr.size;

		arr.data = NULL;
		arr.capacity = 0;
		arr.size = 0;
	}

	template <size_t N>
	Array(const T(&arr)[N]) {
		capacity = N;
		size = N;

		data = new T[capacity];
		for (size_t i = 0; i < size; i++) {
			data[i] = arr[i];
		}
	}

	~Array() {
		delete[] data;
	}

	Array& operator=(const Array& arr) {
		if (this != &arr) {
			T* newData = new T[arr.capacity];
			for (size_t i = 0; i < arr.size; i++) {
				newData[i] = arr.data[i];
			}

			delete[] data;
			data = newData;
			capacity = arr.capacity;
			size = arr.size;
		}
		return *this;
	}

	Array& operator=(Array&& arr) noexcept {
		if (this != &arr) {
			delete[] data;

			data = arr.data;
			capacity = arr.capacity;
			size = arr.size;

			arr.data = NULL;
			arr.capacity = 0;
			arr.size = 0;
		}
		return *this;
	}

	template <size_t N>
	Array& operator=(const T(&arr)[N]) {
		if (capacity < N) {
			delete[] data;
			capacity = N;
			size = N;

			data = new T[capacity];
			for (size_t i = 0; i < size; i++) {
				data[i] = arr[i];
			}
		}
		else {
			for (size_t i = 0; i < N; i++) {
				data[i] = arr[i];
			}
			for (size_t i = N; i < size; i++) {
				data[i] = NULL;
			}
			size = N;
		}
		return *this;
	}

	T& operator[](size_t index) {
		return data[index];
	}
	const T& operator[](size_t index) const {
		return data[index];
	}


	size_t __getCap() {
		return capacity;
	}

	size_t length() {
		return size;
	}

	void push(const T& value) {
		if (size >= capacity) {
			reallocate(capacity + 100);
		}
		data[size++] = value;
	}

	T pop() {
		if (size > 0) {
			T temp = data[--size];
			data[size] = NULL;
			return temp;
		}
		else {
			return NULL;
		}
	}

	void unshift(const T& value) {
		if (size >= capacity) {
			reallocate(capacity + 100);
		}
		for (size_t i = size; i > 0; i--) {
			data[i] = data[i - 1];
		}
		data[0] = value;
		size++;
	}

	T shift() {
		if (size > 0) {
			T temp = data[0];

			size--;
			for (size_t i = 0; i < size; i++) {
				data[i] = data[i + 1];
			}

			data[size] = NULL;
			return temp;
		}
		else {
			return NULL;
		}
	}

	void revers() {
		for (size_t i = 0; i < size / 2; i++) {
			T temp = data[i];
			data[i] = data[size - 1 - i];
			data[size - 1 - i] = temp;
		}
	} //указатели begin()/end() (data/data+size)
};

template <typename T>
void printArr(Array<T>& arr) {
	cout << "Длина массива: " << arr.length() << " - (" << arr.__getCap() << ")" << endl;
	for (int i = 0; i < arr.length(); i++) {
		cout << arr[i] << " ";
	}
	cout << endl;
}


int main() {
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);
	srand(time(NULL));

	int p;
	Array<double> doubl({ 10, 11.1, 12.2, 13.3 });
	Array<char> ch({ 'a', 'b', 'c', 'd' });
	Array<int> empty = Array<int>();

	do {
		cout << ">>>Введите номер: ";
		cin >> p;

		switch (p) {
		case 0: {
			printArr(doubl);
			printArr(ch);
			printArr(empty);
		} break;

		case 1: {
			cout << "Тестирование .push()\n";
			doubl.push(14.4);
			ch.push('e');
			empty.push(1234);

			cout << "Массивы после изменений: \n";
			printArr(doubl);
			printArr(ch);
			printArr(empty);

		} break;

		case 2: {
			cout << "Тестирование .pop()\n";
			cout << "Удаленые значения: \n";
			cout << doubl.pop() << endl;
			cout << ch.pop() << endl;
			cout << empty.pop() << endl;

			cout << "\nМассивы после изменений: \n";
			printArr(doubl);
			printArr(ch);
			printArr(empty);
		} break;

		case 3: {
			cout << "Тестирование .unshift()\n";
			cout << "Удаленые значения: \n";
			doubl.unshift(9.9);
			ch.unshift('g');
			empty.unshift(7);

			cout << "\nМассивы после изменений: \n";
			printArr(doubl);
			printArr(ch);
			printArr(empty);
		} break;

		case 4: {
			cout << "Тестирование .shift()\n";
			cout << "Удаленые значения: \n";
			cout << doubl.shift() << endl;
			cout << ch.shift() << endl;
			cout << empty.shift() << endl;

			cout << "\nМассивы после изменений: \n";
			printArr(doubl);
			printArr(ch);
			printArr(empty);
		} break;


		case -1: cout << "Завершение программы.\n"; break;
		default: cout << "Неверный ввод.\n"; break;
		}

		cout << "\n===================================\n\n";
	} while (p != -1);

	system("pause");
	return 0;
}