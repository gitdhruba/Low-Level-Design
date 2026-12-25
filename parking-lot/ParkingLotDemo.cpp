#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <thread>

#include "./vehicle/Vehicle.hpp"
#include "./parking-lot/ParkingLot.hpp"
#include "./Exceptions.hpp"

static void ParkUnparkTest(ParkingLot &parkingLot, std::vector<std::unique_ptr<Vehicle>> &vehiles) {
    // Park
    for (const auto &v : vehiles) {
        std::cout << "Trying to park: " << v->GetNumber() << " --- > ";
        try {
            std::pair<int, int> slot = parkingLot.ParkVehicle(*v);
            std::cout << "parked at level: " << slot.first << " and slot: " << slot.second << std::endl;
        }
        catch (const Exception &e) {
            std::cerr << "Exception occured while parking: " << e.what() << std::endl;
        }
    }

    // Unpark
    for (const auto &v : vehiles) {
        std::cout << "Trying to un-park: " << v->GetNumber() << " --- > ";
        try {
            parkingLot.UnparkVehicle(*v);
            std::cout << "unparked !!" << std::endl;
        }
        catch (const Exception &e) {
            std::cerr << "Exception occured while un-parking: " << e.what() << std::endl;
        }
    }
}

int main() {
    std::cout << "**************** Parking Lot ********************" << std::endl;
    std::vector<std::map<VehicleType, int>> parkingLotMap = {
        {
            {VehicleType::MOTORCYCLE, 2},
            {VehicleType::CAR, 10},
            {VehicleType::TRUCK, 5}
        },
        {
            {VehicleType::MOTORCYCLE, 8},
            {VehicleType::CAR, 10},
            {VehicleType::TRUCK, 3}
        },
        {
            {VehicleType::MOTORCYCLE, 10},
            {VehicleType::CAR, 10},
            {VehicleType::TRUCK, 2}
        },
        {
            {VehicleType::MOTORCYCLE, 12},
            {VehicleType::CAR, 8},
            {VehicleType::TRUCK, 0}
        },
        {
            {VehicleType::MOTORCYCLE, 16},
            {VehicleType::CAR, 4},
            {VehicleType::TRUCK, 0}
        },
    };

    std::cout << "Initializing parking lot with " << parkingLotMap.size() << " levels " << std::endl;
    ParkingLot   parkingLot(parkingLotMap);
    const int nMotorcycles = 22, nCars = 16, nTrucks = 8;
    std::vector<std::unique_ptr<Vehicle>> motorcycles(nMotorcycles);
    std::vector<std::unique_ptr<Vehicle>> cars(nCars);
    std::vector<std::unique_ptr<Vehicle>> trucks(nTrucks);

    std::thread tMotorcycles(
        [&]() {
            for (int i = 0; i < nMotorcycles; i++) {
                std::string num = "MOTORCYCLE: 000" + std::to_string(i + 1);
                motorcycles[i] = VehicleFactory::FromType(VehicleType::MOTORCYCLE, num);
            }

            ParkUnparkTest(parkingLot, motorcycles);
        }
    );

    std::thread tCars(
        [&]() {
            for (int i = 0; i < nCars; i++) {
                std::string num = "CAR: 000" + std::to_string(i + 1);
                cars[i] = VehicleFactory::FromType(VehicleType::CAR, num);
            }

            ParkUnparkTest(parkingLot, cars);
        }
    );

    std::thread tTrucks(
        [&]() {
            for (int i = 0; i < nTrucks; i++) {
                std::string num = "TRUCK: 000" + std::to_string(i + 1);
                trucks[i] = VehicleFactory::FromType(VehicleType::TRUCK, num);
            }

            ParkUnparkTest(parkingLot, trucks);
        }
    );

    tMotorcycles.join();
    tCars.join();
    tTrucks.join();

    std::cout << "************* Parking test ended *****************" << std::endl;
    return 0;
}