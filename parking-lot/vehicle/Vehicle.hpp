#ifndef _VEHICLE_
#define _VEHICLE_

#include <memory>
#include <string>

#include "./VehicleType.hpp"
#include "../Exceptions.hpp"

class Vehicle {
    private:
        VehicleType type;
        std::string vehicleNumber;

    public:
        Vehicle(VehicleType type, const std::string &num) : type(type), vehicleNumber(num) {
            
        }

        VehicleType GetType() const {
            return type;
        }

        std::string GetNumber() const {
            return vehicleNumber;
        }

}; 


class Motorcycle : public Vehicle {
    public:
        Motorcycle(const std::string &num) : Vehicle(VehicleType::MOTORCYCLE, num) {}
};

class Car : public Vehicle {
    public:
        Car(const std::string &num) : Vehicle(VehicleType::CAR, num) {}
};

class Truck : public Vehicle {
    public:
        Truck(const std::string &num) : Vehicle(VehicleType::TRUCK, num) {}
};


class VehicleFactory {
    public:
        static std::unique_ptr<Vehicle> FromType(VehicleType type, const std::string &num) {
            switch (type) {
                case VehicleType::MOTORCYCLE:
                    return std::make_unique<Motorcycle>(num);

                case VehicleType::CAR:
                    return std::make_unique<Car>(num);
                    
                case VehicleType::TRUCK:
                    return std::make_unique<Truck>(num);

                default:
                    return nullptr;
            }
        }
};

#endif