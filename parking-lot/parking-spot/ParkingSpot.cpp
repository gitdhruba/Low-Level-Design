#include "./ParkingSpot.hpp"

ParkingSpot::ParkingSpot(VehicleType type, int id) {
    maxVehicleType = type;
    spotId = id;
    isFree = true;
    parkedVehicleNum = "";
}

ParkingSpot::~ParkingSpot() {
    isFree = true;
    parkedVehicleNum = "";
}

bool ParkingSpot::IsAvailable() {
    std::lock_guard<std::mutex> lock(mtx);
    return isFree;
}

VehicleType ParkingSpot::GetMaxSupportedType() const {
    return maxVehicleType;
}

bool ParkingSpot::CanFitVehicleType(VehicleType type, bool strictFit) {
    if (strictFit) {
        return (type == maxVehicleType);
    }
    else {
        return (type <= maxVehicleType);
    }
}

bool ParkingSpot::ParkVehicle(const Vehicle &vehicle, bool strictFit) {
    std::lock_guard<std::mutex> lock(mtx);
    if (!CanFitVehicleType(vehicle.GetType(), strictFit)) {
        throw VehicleNotSupportedException();
    }

    if (!isFree) {
        throw SlotNotFreeException();
    }

    isFree = false;
    parkedVehicleNum = vehicle.GetNumber();
    return true;
}

void ParkingSpot::UnParkVehicle() {
    std::lock_guard<std::mutex> lock(mtx);
    parkedVehicleNum = "";
    isFree = true;
}