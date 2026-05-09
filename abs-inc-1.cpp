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

    std::string get_output_address() const {
        return city + ", " + street + ", " + std::to_string(house) + ", " + std::to_string(apartment);
    }
};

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

    std::ofstream out("out.txt");
    out << n << "\n";
    for (int i = n - 1; i >= 0; i--) {
        out << addresses[i]->get_output_address() << "\n";
    }
    out.close();

    for (int i = 0; i < n; i++) delete addresses[i];
    delete[] addresses;

    return 0;
}
