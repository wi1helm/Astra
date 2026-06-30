#ifndef IDATAGENERATOR_H
#define IDATAGENERATOR_H

#include "dataset.h"

/**
 * @brief Interface for generating datasets.
 *
 * Different implementations define different datasets.
 * Could be a testGenerator or simpleGenerator to only generate datasets to liking / testing.
 */
class IDataGenerator
{
public:
    virtual ~IDataGenerator() = default;

    virtual DataSet generate() = 0;
};

#endif // IDATAGENERATOR_H
