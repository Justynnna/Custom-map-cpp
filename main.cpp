#include <iostream>
#include <cassert>
#include "mymap.h" // Replace with your actual header file name

void test_basic_insertion() {
    Map<std::string, int> age_map;

    // Test set_value (insert)
    age_map.set_value("Alice", 25);
    age_map.set_value("Bob", 30);

    // Test Proxy assignment operator[]
    age_map["Charlie"] = 35;

    // Verify values using implicit conversion
    int alice_age = age_map["Alice"];
    int bob_age = age_map["Bob"];
    int charlie_age = age_map["Charlie"];

    assert(alice_age == 25);
    assert(bob_age == 30);
    assert(charlie_age == 35);

    // Test default value for non-existent key
    int unknown_age = age_map["David"];
    assert(unknown_age == 0);

    std::cout << "Test 1: Basic insertion and retrieval passed!\n";
}

void test_value_update() {
    Map<std::string, std::string> city_map;

    city_map["John"] = "London";
    assert(std::string(city_map["John"]) == "London");

    // Update existing key
    city_map["John"] = "Paris";
    assert(std::string(city_map["John"]) == "Paris");

    std::cout << "Test 2: Value updating passed!\n";
}

void test_append_and_iteration() {
    Map<int, char> alphabet;

    // Append adds to the end of the list
    alphabet.append(1, 'A');
    alphabet.append(2, 'B');
    alphabet.append(3, 'C');

    // Test iterator loop
    int count = 0;
    for (auto it = alphabet.begin(); it != alphabet.end(); it++) {
        count++;
        if (count == 1) {
            assert(it->key == 1 && it->value == 'A');
        } else if (count == 2) {
            assert(it->key == 2 && it->value == 'B');
        } else if (count == 3) {
            assert(it->key == 3 && it->value == 'C');
        }
    }
    assert(count == 3);

    std::cout << "Test 3: Append and Iteration passed!\n";
}

int main() {
    std::cout << "=== Running Map Template Tests ===\n\n";

    test_basic_insertion();
    test_value_update();
    test_append_and_iteration();

    std::cout << "\n=== All tests passed successfully! ===\n";
    return 0;
}


