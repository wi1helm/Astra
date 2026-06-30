#ifndef DEFAULTDATAGENERATOR_H
#define DEFAULTDATAGENERATOR_H

#include "idatagenerator.h"

/**
 * @brief Default dataset generator
 */
class DefaultDataGenerator : public IDataGenerator
{
public:
    DataSet generate() override;
};

#endif // DEFAULTDATAGENERATOR_H
