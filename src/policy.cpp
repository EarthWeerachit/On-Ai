#include "or_creator/policy.hpp"

#include <utility>

namespace or_creator {

ValidationReport BriefValidator::validate(const DesignBrief& brief) const {
    ValidationReport report;
    const auto add = [&report](std::string code, std::string message) {
        report.issues.push_back({std::move(code), std::move(message), true});
    };

    if (brief.project_name.empty()) add("BRIEF_PROJECT_NAME", "project_name is required");
    if (brief.design_goal.empty()) add("BRIEF_GOAL", "design_goal is required");
    if (brief.target_audience.empty()) add("BRIEF_AUDIENCE", "target_audience is required");
    if (brief.canvas.width == 0 || brief.canvas.height == 0)
        add("BRIEF_CANVAS", "canvas dimensions must be positive");
    if (brief.canvas.width > 16384 || brief.canvas.height > 16384)
        add("BRIEF_DIMENSION_LIMIT", "canvas dimension exceeds 16384 pixels");
    if (brief.language.empty()) add("BRIEF_LANGUAGE", "language is required");
    if (brief.key_message.empty()) add("BRIEF_MESSAGE", "key_message is required");
    if (brief.approval_owner.empty()) add("BRIEF_OWNER", "approval_owner is required");
    if (brief.brand_guide_reference.empty())
        add("BRIEF_BRAND", "provide brand guide reference or NO_BRAND_GUIDE");

    return report;
}

ValidationReport AssetRightsGate::validate(
    const std::vector<AssetReference>& assets) const {
    ValidationReport report;
    for (const auto& asset : assets) {
        if (asset.asset_id.empty()) {
            report.issues.push_back({
                "RIGHTS_MISSING_ID", "asset_id is required", true});
        }
        if (asset.rights == RightsState::Unknown) {
            report.issues.push_back({
                "RIGHTS_UNKNOWN",
                "asset " + asset.asset_id + " has unknown rights",
                true});
        }
        if (asset.rights == RightsState::Licensed &&
            asset.license_reference.empty()) {
            report.issues.push_back({
                "RIGHTS_LICENSE_REFERENCE",
                "licensed asset " + asset.asset_id +
                    " requires license reference",
                true});
        }
    }
    return report;
}

ValidationReport HumanApprovalGate::validate(
    const HumanApproval& approval,
    const std::string& digest,
    const std::string& owner) const {
    ValidationReport report;
    if (approval.decision != "APPROVED")
        report.issues.push_back({
            "APPROVAL_NOT_GRANTED",
            "explicit APPROVED decision required",
            true});
    if (owner.empty() || approval.approver_id != owner)
        report.issues.push_back({
            "APPROVAL_OWNER_MISMATCH",
            "approver does not match configured owner",
            true});
    if (digest.empty() || approval.artifact_sha256 != digest)
        report.issues.push_back({
            "APPROVAL_DIGEST_MISMATCH",
            "approval must bind to exact artifact digest",
            true});
    if (approval.approved_at_utc.empty())
        report.issues.push_back({
            "APPROVAL_TIMESTAMP_MISSING",
            "approval timestamp required",
            true});
    return report;
}

} // namespace or_creator
