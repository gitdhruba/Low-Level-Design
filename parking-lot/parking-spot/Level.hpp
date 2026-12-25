#ifndef _LEVEL_
#define _LEVEL_

#include <map>
#include <vector>
#include <memory>

#include "../vehicle/Vehicle.hpp"
#include "./ParkingSpot.hpp"

class Level {
    private:
        int     levelNum;
        std::vector<std::unique_ptr<ParkingSpot>> spots;
        std::map<VehicleType, int> availableSlots;

    public: 
        Level(int num, const std::map<VehicleType, int> &spotCounts);
        ~Level();

        int ParkVehicle(const Vehicle &vehicle, bool strictFit);
        void UnparkVehicle(int spotId);
};

#endif