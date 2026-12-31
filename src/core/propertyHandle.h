#ifndef CORE__PROPERTY_HANDLE_H
#define CORE__PROPERTY_HANDLE_H

template <typename T>
class PropertyHandle {

public:

    PropertyHandle() = delete;
    PropertyHandle(const PropertyHandle&) = delete;
    PropertyHandle& operator=(const PropertyHandle&) = delete;

    inline PropertyHandle(T& val, void (*callback)(T* prop)): value(val), callbackFunction{callback} {}
    inline ~PropertyHandle() {
        applyFirst();
    }

    inline T& getReference() {
        return value;
    }

    inline void applyFirst() {
        callbackFunction(&value);
    }

private:

    T& value;
    void (*callbackFunction)(T* prop);

};

#endif