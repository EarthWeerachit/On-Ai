#pragma once

#include "or_creator/adapters.hpp"
#include "or_creator/policy.hpp"

#include <memory>
#include <string>
#include <vector>

namespace or_creator {

struct DesignJobRequest {
    std::string job_id;
    DesignBrief brief;
    std::vector<AssetReference> references;
    CreativeDirection direction;
    bool mock_mode_allowed{true};
};

struct DesignJobPlan {
    bool accepted{false};
    JobState state{JobState::Draft};
    std::vector<ValidationIssue> blocking_issues;
    PromptManifest prompt;
};

class GraphicDesignAgent {
public:
    explicit GraphicDesignAgent(std::shared_ptr<IRenderingAdapter> renderer);

    [[nodiscard]] DesignJobPlan prepare(const DesignJobRequest& request) const;
    [[nodiscard]] RenderResult render_mock(
        const DesignJobRequest& request,
        const DesignJobPlan& plan) const;

private:
    std::shared_ptr<IRenderingAdapter> renderer_;
    BriefValidator brief_validator_;
    AssetRightsGate rights_gate_;
};

} // namespace or_creator
