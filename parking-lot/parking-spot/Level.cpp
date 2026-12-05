#include <iostream>

#include "./Level.hpp"

Level::Level(int num, const std::map<VehicleType, int> &spotCounts) {
    levelNum = num;
    int idx = 0;
    for (const auto &it : spotCounts) {
        for (int i = 0; i < it.second; i++) {
            spots.emplace_back(std::make_unique<ParkingSpot>(it.first, idx++));
        }
    }

    availableSlots = spotCounts;
}

Level::~Level() {
    for (auto &spot : spots) {
        spot->UnParkVehicle();
    }
}


int Level::ParkVehicle(const Vehicle &vehicle, bool strictFit = true) {
    for (int i = 0; i < (int)spots.size(); i++) {
        bool assigned = false;
        try {
            assigned = spots[i]->ParkVehicle(vehicle, strictFit);
        }
        catch (const Exception &e) {
            // std::cerr << "Error while parking vehicle: " << vehicle->GetNumber() << " -> " << e.what() << std::endl;
            assigned = false;
        }

        if (assigned) {
            std::cout << "Vehicle " << vehicle.GetNumber() << " is parked at level " << levelNum << " spot number " << i << std::endl;
            availableSlots[spots[i]->GetMaxSupportedType()]--;
            return i;
        }
    }
    
    return -1;
}

void Level::UnparkVehicle(int spotId) {
    if ((spotId < 0) || (spotId >= (int)spots.size())) {
        throw InvalidParkingSpotException();
    }

    if (!spots[spotId]->IsAvailable()) {
        spots[spotId]->UnParkVehicle();
        availableSlots[spots[spotId]->GetMaxSupportedType()]++;
    }
    
}