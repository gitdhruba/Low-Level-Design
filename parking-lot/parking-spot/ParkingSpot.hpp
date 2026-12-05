#ifndef _PARKINGSPOT_
#define _PARKINGSPOT_

#include <mutex>
#include <memory>
#include <string>

#include "../vehicle/Vehicle.hpp"
#include "../Exceptions.hpp"

class ParkingSpot {
    private:    
        VehicleType     maxVehicleType;
        int             spotId;
        std::mutex      mtx;
        bool            isFree;
        std::string     parkedVehicleNum;

    public:
        ParkingSpot(VehicleType type, int id);

        ~ParkingSpot();

        bool IsAvailable();
        VehicleType GetMaxSupportedType() const;
        bool CanFitVehicleType(VehicleType type, bool strictFit);
        bool ParkVehicle(const Vehicle &vehicle, bool strictFit);
        void UnParkVehicle();
};

#endif