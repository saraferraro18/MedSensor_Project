#ifndef DATAPOINT_H
#define DATAPOINT_H

#include <ctime>


class DataPoint {
private:
    std::time_t timestamp;

public:
    DataPoint(); //timestamp inizializzato al tempo corrente
    DataPoint(std::time_t timestamp);
    virtual ~DataPoint()=default;
    std::time_t getTimestamp() const;
    void setTimestamp(std::time_t t);

};

#endif // DATAPOINT_H

