#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace or_creator {

inline constexpr char kVersion[] = "1.0.0";
inline constexpr char kWorkflowId[] = "OR-AI-ARTISTS-GD-CDCI-001";

enum class AssetType {
    Poster,
    SocialGraphic,
    Banner,
    LogoExploration,
    PresentationVisual
};

enum class RightsState {
    OwnerProvided,
    Licensed,
    PublicDomain,
    Unknown
};

enum class JobState {
    Draft,
    Blocked,
    PlanReady,
    MockRendered
};

struct Canvas {
    std::uint32_t width{0};
    std::uint32_t height{0};
    std::uint32_t target_dpi{0};
};

struct DesignBrief {
    std::string project_name;
    std::string design_goal;
    std::string target_audience;
    AssetType asset_type{AssetType::Poster};
    Canvas canvas;
    std::string language;
    std::string key_message;
    std::string approval_owner;
    std::string brand_guide_reference;
    std::vector<std::string> output_formats;
};

struct AssetReference {
    std::string asset_id;
    std::string origin;
    RightsState rights{RightsState::Unknown};
    std::string license_reference;
};

struct CreativeDirection {
    std::string visual_concept;
    std::string visual_tone;
    std::string composition;
    std::string hierarchy;
};

struct ValidationIssue {
    std::string code;
    std::string message;
    bool critical{true};
};

struct ValidationReport {
    std::vector<ValidationIssue> issues;

    [[nodiscard]] bool passed() const noexcept {
        for (const auto& issue : issues) {
            if (issue.critical) return false;
        }
        return true;
    }
};

struct PromptManifest {
    std::string prompt_id;
    std::string workflow_version{kVersion};
    std::string adapter_id;
    std::string model_id;
    std::string positive_prompt;
    std::string negative_constraints;
};

struct HumanApproval {
    std::string approver_id;
    std::string artifact_sha256;
    std::string decision;
    std::string approved_at_utc;
};

} // namespace or_creator
