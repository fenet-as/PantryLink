#ifndef PERSISTENCE_HPP
#define PERSISTENCE_HPP

#include <string>
#include "models.hpp"
#include "custom_array.hpp"

class Persistence {
public:
    static bool loadInventory(
        const std::string& filename,
        CustomArray<FoodBatch>& inventory
    );

    static bool saveInventory(
        const std::string& filename,
        const CustomArray<FoodBatch>& inventory
    );

    static bool loadShelters(
        const std::string& filename,
        CustomArray<Shelter>& shelters
    );

    static bool saveShelters(
        const std::string& filename,
        const CustomArray<Shelter>& shelters
    );
        static bool loadPendingClaims(
        const std::string& filename,
        CustomArray<ClaimRequest>& claims
    );

    static bool savePendingClaims(
        const std::string& filename,
        const CustomArray<ClaimRequest>& claims
    );
        static bool saveClaimHistory(
        const std::string& filename,
        const CustomArray<ClaimRecord>& records);

    static bool loadClaimHistory(
        const std::string& filename,
        CustomArray<ClaimRecord>& records);

    static bool saveAllocations(
        const std::string& filename,
        const CustomArray<AllocationRecord>& records);

    static bool loadAllocations(
        const std::string& filename,
        CustomArray<AllocationRecord>& records);
};

#endif