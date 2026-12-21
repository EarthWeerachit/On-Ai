#pragma once

#include "or_creator/domain.hpp"

#include <string>
#include <vector>

namespace or_creator {

class BriefValidator {
public:
    [[nodiscard]] ValidationReport validate(const DesignBrief& brief) const;
};

class AssetRightsGate {
public:
    [[nodiscard]] ValidationReport validate(
        const std::vector<AssetReference>& assets) const;
};

class HumanApprovalGate {
public:
    [[nodiscard]] ValidationReport validate(
        const HumanApproval& approval,
        const std::string& expected_digest,
        const std::string& expected_owner) const;
};

} // namespace or_creator
