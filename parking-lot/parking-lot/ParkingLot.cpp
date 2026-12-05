#include "./ParkingLot.hpp"

ParkingLot::ParkingLot(const std::vector<std::map<VehicleType, int>> &slots) {
    for (int i = 0; i < (int)slots.size(); i++) {
        levels.emplace_back(std::make_unique<Level>(i, slots[i]));
    }

    parkingMap.clear();
}

ParkingLot::~ParkingLot() {
    for (auto &it : parkingMap) {
        int level = it.second.first;
        int spot = it.second.second;
        levels[level]->UnparkVehicle(spot);
    }

    parkingMap.clear();
}

std::pair<int, int> ParkingLot::ParkVehicle(const Vehicle &vehicle) {
    const std::string &vehicleNum = vehicle.GetNumber();
    const VehicleType type = vehicle.GetType();

    {
        std::lock_guard<std::mutex> lock(mtx);
        const std::map<std::string, std::pair<int, int>>::const_iterator it = parkingMap.find(vehicleNum);
        if (it != parkingMap.end()) {
            throw VehicleAlreadyParkedException();
        }
    }
    
    std::pair<int, int> assignedSlot = AcquireBestFitSlot(vehicle);
    if ((assignedSlot.first == -1) || (assignedSlot.second == -1)) {
        throw SlotNotAvailableException();
    }
    
    {
        std::lock_guard<std::mutex> lock(mtx);
        parkingMap[vehicleNum] = assignedSlot;
    }

    return assignedSlot;
}

void ParkingLot::UnparkVehicle(const Vehicle &vehicle) {
    const std::string &vehicleNum = vehicle.GetNumber();

    std::lock_guard<std::mutex> lock(mtx);
    const std::map<std::string, std::pair<int, int>>::const_iterator it = parkingMap.find(vehicleNum);
    if (it != parkingMap.end()) {
        const std::pair<int, int> assignedSlot = it->second;
        levels[assignedSlot.first]->UnparkVehicle(assignedSlot.second);
        parkingMap.erase(it);
    }
}

std::pair<int, int> ParkingLot::AcquireBestFitSlot(const Vehicle &vehicle) {
    // try strict fit first
    bool strictFit = true;
    for (int i = 0; i < (int)levels.size(); i++) {
        int slot = -1;
        try {
            slot = levels[i]->ParkVehicle(vehicle, strictFit);
        }
        catch (const Exception &e) {

        }
        
        if (slot != -1) {
            return std::make_pair(i, slot);
        }
    }

    // try loose fit
    strictFit = false;
    for (int i = 0; i < (int)levels.size(); i++) {
        int slot = -1;
        try {
            slot = levels[i]->ParkVehicle(vehicle, strictFit);
        }
        catch (const Exception &e) {

        }
        
        if (slot != -1) {
            return std::make_pair(i, slot);
        }
    }

    return std::make_pair(-1, -1);
}
