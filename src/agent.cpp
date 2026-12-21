#include "or_creator/agent.hpp"

#include <utility>

namespace or_creator {

GraphicDesignAgent::GraphicDesignAgent(
    std::shared_ptr<IRenderingAdapter> renderer)
    : renderer_(std::move(renderer)) {}

DesignJobPlan GraphicDesignAgent::prepare(
    const DesignJobRequest& request) const {
    DesignJobPlan plan;

    if (request.job_id.empty()) {
        plan.blocking_issues.push_back({
            "JOB_ID_REQUIRED", "job_id is required", true});
    }

    const ValidationReport brief = brief_validator_.validate(request.brief);
    plan.blocking_issues.insert(
        plan.blocking_issues.end(), brief.issues.begin(), brief.issues.end());

    const ValidationReport rights =
        rights_gate_.validate(request.references);
    plan.blocking_issues.insert(
        plan.blocking_issues.end(), rights.issues.begin(), rights.issues.end());

    if (!request.mock_mode_allowed) {
        plan.blocking_issues.push_back({
            "LIVE_RENDER_DISABLED",
            "live rendering is not implemented in V1.0.0 core",
            true});
    }

    if (!plan.blocking_issues.empty()) {
        plan.state = JobState::Blocked;
        return plan;
    }

    plan.prompt.prompt_id = request.job_id + ".prompt.v1";
    plan.prompt.workflow_version = kVersion;
    plan.prompt.adapter_id = "or.mock-render.v1";
    plan.prompt.model_id = "MOCK_ONLY";
    plan.prompt.positive_prompt =
        request.direction.visual_concept + " | " +
        request.direction.visual_tone + " | " +
        request.direction.composition + " | " +
        request.direction.hierarchy;
    plan.prompt.negative_constraints =
        "No unlicensed references; do not invent brand rules; "
        "preserve approved copy; no watermark removal.";

    plan.accepted = true;
    plan.state = JobState::PlanReady;
    return plan;
}

RenderResult GraphicDesignAgent::render_mock(
    const DesignJobRequest& request,
    const DesignJobPlan& plan) const {
    RenderResult result;
    result.is_mock = true;

    if (!plan.accepted || plan.state != JobState::PlanReady) {
        result.error_code = "PLAN_NOT_ACCEPTED";
        result.error_message =
            "render blocked because plan is not accepted";
        return result;
    }

    if (!renderer_ ||
        renderer_->adapter_id() != "or.mock-render.v1") {
        result.error_code = "MOCK_ADAPTER_UNAVAILABLE";
        result.error_message =
            "explicit mock renderer is not registered";
        return result;
    }

    return renderer_->render(RenderRequest{
        request.job_id,
        plan.prompt,
        request.brief.canvas});
}

} // namespace or_creator
