#ifndef _EXCEPTION_
#define _EXCEPTION_

#include <exception>
#include <string>

class Exception : public std::exception {
    protected:
        std::string message;

    public:
        Exception(const std::string &msg) {
            message = msg;
        }

        const char* what() const noexcept final {
            return message.c_str();
        }
};

class SlotNotFreeException : Exception {
    public:
        SlotNotFreeException() : Exception("Slot already occupied !!!") {}
};

class VehicleNotSupportedException : Exception {
    public:
        VehicleNotSupportedException() : Exception("Vehicle is not supported !!!") {}
};

class InvalidParkingSpotException : Exception {
    public:
        InvalidParkingSpotException() : Exception("Invalid Parking spot !!!") {}
};

class SlotNotAvailableException : Exception {
    public:
        SlotNotAvailableException() : Exception("No slot available in parking !!!") {}
};

class VehicleAlreadyParkedException : Exception {
    public:
        VehicleAlreadyParkedException() : Exception("Vehicle is already parked !!!") {}
};

#endif