#pragma once

#include <map>
#include <array>
#include <cstdint>
#include <glm/glm.hpp>

class Generator
{
private:
    enum CellFlags : uint16_t
    {
        NBR_0V = 0b000000001, // V flags indicate that a neighbour has been visited
        NBR_1V = 0b000000010,
        NBR_2V = 0b000000100,
        NBR_3V = 0b000001000,
        NBR_0C = 0b000010000, // C flags indicate that a neighbour has been completed and should not be revisited
        NBR_1C = 0b000100000,
        NBR_2C = 0b001000000,
        NBR_3C = 0b010000000,
        OCC    = 0b100000000,
    };

    struct CellData
    {
        uint16_t vertex;
        CellFlags flags;
    };

    enum CellID : uint8_t
    {
        X_PYPZ,
        X_NYPZ,
        X_PYNZ,
        X_NYNZ,

        Y_PXPZ,
        Y_NXPZ,
        Y_PXNZ,
        Y_NXNZ,

        Z_PXPY,
        Z_NXPY,
        Z_PXNY,
        Z_NXNY,
    };

    struct CellPosition
    {
        glm::ivec3 cube_center;
        CellID cell;
    };

private:
    std::map<CellPosition, CellData> active_cell_map;
    std::map<CellPosition, CellData> occupied_cell_map;

public:
    Generator();

    void step();

private:
    CellPosition navigateNeighbour(CellPosition origin, uint8_t n);
    uint8_t unNavigateNeighbour(CellPosition origin, CellPosition neighbour);
};