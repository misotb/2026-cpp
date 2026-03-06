#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
class ArrayList {
public:
	double* data;
	int size;
	int capacity;
	ArrayList() {
		size = 0;
		capacity = 4;
		data = new double[capacity];
	}
	void resize(int newcapacity) {
		double* newdata = new double[newcapacity];
		for (int i = 0; i < size; ++i) {
			newdata[i] = data[i];
		}
		delete[] data;
		data = newdata;
		capacity = newcapacity;
	}
	void add(double value) {
		if (size == capacity) {
			resize(capacity * 2);
		}
		data[size] = value;
		size++;
	}
	double get(int index) {
		if ((index < 0) || (index >= size)) {
			std::cout << "Error: index" << index << "out of acceptable values [0, " << size << ")" << std::endl;
			return 0;
		}
		return data[index];
	}
	void set(int index, double value) {
		if ((index < 0) || (index >= size)) {
			std::cout << "Error: index" << index << "out of acceptable values [0, " << size << ")" << std::endl;
			return;
		}
		data[index] = value;
	}
	int getsize() {
		return size;
	}
	void remove(int index) {
		if ((index < 0) || (index >= size)) {
			std::cout << "Error: index" << index << "out of acceptable values [0, " << size << ")" << std::endl;
			return;
		}
		for (int i = index; i < size - 1; ++i) {
			data[i] = data[i + 1];
		}
		--size;
	}
	void print() {
		std::cout << "[";
		for (int i = 0; i < size; ++i) {
			std::cout << data[i];
			if (i != size - 1) {
				std::cout << " ";
			}
		}
		std::cout << "]" << std::endl;
	}
	void insert(int index, double value) {
		if ((index < 0) || (index >= size)) {
			std::cout << "Error: index" << index << "out of acceptable values [0, " << size << ")" << std::endl;
			return;
		}
		add(0);
		for (int i = size - 2; i > index - 1; --i) {
			data[i + 1] = data[i];
		}
		data[index] = value;
	}
	void clear() {
		size = 0;
	}
	void contains(double value) {
		for (int i = 0; i < size; ++i) {
			if (data[i] == value) {
				std::cout << "Value found. Index:" << i << std::endl;
				return;
			}
		}
		std::cout << "Value not found" << std::endl;
	}
	void savetofile(const char* filename) {
		FILE* file = fopen(filename, "w");
		if (file == NULL) {
			return;
		}
		fprintf(file, "%d\n", capacity);
		fprintf(file, "%d\n", size);
		for (int i = 0; i < size; ++i) {
			fprintf(file, "%lf ", data[i]);
		}
		fclose(file);
	}
	void getfromfile(const char* filename) {
		FILE* file = fopen(filename, "r");
		if (file == NULL) {
			return;
		}
		fscanf(file, "%d\n", &capacity);
		fscanf(file, "%d\n", &size);
		for (int i = 0; i < size; ++i) {
			fscanf(file, "%lf", &data[i]);
		}
		fclose(file);
	}
~ArrayList() {
	delete[] data;
}
};
int main() {
	ArrayList a;
	ArrayList b;
	a.add(1.0);
	a.add(2.0);
	a.add(3.0);
	a.add(4.0);
	a.add(5.0);
	a.add(6.0);
	a.insert(4, 4.5);
	a.remove(3);
	a.contains(2.0);
	a.print();
	b.resize(a.getsize());
	a.savetofile("filingfile.bin");
	b.getfromfile("filingfile.bin");
	b.print();
	return 0;
}