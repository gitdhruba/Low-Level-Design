#ifndef _PARKINGLOT_
#define _PARKINGLOT_

#include <vector>
#include <map>
#include <memory>
#include <mutex>

#include "../parking-spot/Level.hpp"

class ParkingLot {
    private:
        std::vector<std::unique_ptr<Level>> levels;
        std::mutex         mtx;
        std::map<std::string, std::pair<int, int>> parkingMap;

    public:
        ParkingLot(const std::vector<std::map<VehicleType, int>> &slots);

        ~ParkingLot();

        std::pair<int, int> ParkVehicle(const Vehicle &vehicle);

        void UnparkVehicle(const Vehicle &vehicle);

    private:
        std::pair<int, int> AcquireBestFitSlot(const Vehicle &vehicle);
};

#endif