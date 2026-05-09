#include <iostream>
#include <fstream>
#include <string>

class address {
private:
    std::string city;
    std::string street;
    int house;
    int apartment;

public:
    address(std::string city, std::string street, int house, int apartment)
        : city(city), street(street), house(house), apartment(apartment) {}

    std::string get_city() const {
        return city;
    }

    std::string get_output_address() const {
        return city + ", " + street + ", " + std::to_string(house) + ", " + std::to_string(apartment);
    }
};

void sort(address** addresses, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (addresses[j]->get_city() > addresses[j + 1]->get_city()) {
                address* tmp = addresses[j];
                addresses[j] = addresses[j + 1];
                addresses[j + 1] = tmp;
            }
        }
    }
}

int main() {
    std::ifstream in("in.txt");
    int n;
    in >> n;
    in.ignore();

    address** addresses = new address*[n];

    for (int i = 0; i < n; i++) {
        std::string city, street;
        int house, apartment;
        std::getline(in, city);
        std::getline(in, street);
        in >> house >> apartment;
        in.ignore();
        addresses[i] = new address(city, street, house, apartment);
    }

    in.close();

    sort(addresses, n);

    std::ofstream out("out.txt");
    out << n << "\n";
    for (int i = 0; i < n; i++) {
        out << addresses[i]->get_output_address() << "\n";
    }
    out.close();

    for (int i = 0; i < n; i++) delete addresses[i];
    delete[] addresses;

    return 0;
}
