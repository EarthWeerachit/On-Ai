#include "or_creator/agent.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <vector>

using namespace or_creator;

namespace {

DesignJobRequest valid_request() {
    DesignJobRequest request;
    request.job_id = "gd-job-001";
    request.brief.project_name = "Test Campaign";
    request.brief.design_goal = "Awareness poster";
    request.brief.target_audience = "General audience";
    request.brief.canvas = {1200, 1600, 300};
    request.brief.language = "en-US";
    request.brief.key_message = "Approved headline";
    request.brief.approval_owner = "owner-001";
    request.brief.brand_guide_reference = "NO_BRAND_GUIDE";
    request.direction = {
        "minimal geometric concept",
        "professional",
        "centered composition",
        "headline first"};
    return request;
}

} // namespace

TEST(BriefValidator, AcceptsCompleteBrief) {
    const auto request = valid_request();
    EXPECT_TRUE(BriefValidator{}.validate(request.brief).passed());
}

TEST(BriefValidator, RejectsZeroCanvas) {
    auto request = valid_request();
    request.brief.canvas.width = 0;
    EXPECT_FALSE(BriefValidator{}.validate(request.brief).passed());
}

TEST(BriefValidator, RejectsOversizedCanvas) {
    auto request = valid_request();
    request.brief.canvas.width = 16385;
    EXPECT_FALSE(BriefValidator{}.validate(request.brief).passed());
}

TEST(RightsGate, BlocksUnknownRights) {
    const std::vector<AssetReference> assets{
        {"ref-1", "external", RightsState::Unknown, ""}};
    EXPECT_FALSE(AssetRightsGate{}.validate(assets).passed());
}

TEST(RightsGate, AcceptsOwnerProvided) {
    const std::vector<AssetReference> assets{
        {"ref-1", "owner-upload", RightsState::OwnerProvided, ""}};
    EXPECT_TRUE(AssetRightsGate{}.validate(assets).passed());
}

TEST(RightsGate, RequiresLicenseReference) {
    const std::vector<AssetReference> assets{
        {"ref-1", "licensed-source", RightsState::Licensed, ""}};
    EXPECT_FALSE(AssetRightsGate{}.validate(assets).passed());
}

TEST(ApprovalGate, RequiresExactDigestAndOwner) {
    const HumanApproval approval{
        "owner-001",
        "abc123",
        "APPROVED",
        "2026-12-20T00:00:00Z"};

    EXPECT_TRUE(HumanApprovalGate{}.validate(
        approval, "abc123", "owner-001").passed());
    EXPECT_FALSE(HumanApprovalGate{}.validate(
        approval, "different", "owner-001").passed());
    EXPECT_FALSE(HumanApprovalGate{}.validate(
        approval, "abc123", "other-owner").passed());
}

TEST(Agent, BuildsMockPlanAndReceipt) {
    const auto request = valid_request();
    const auto renderer = std::make_shared<MockRenderAdapter>();
    GraphicDesignAgent agent(renderer);

    const DesignJobPlan plan = agent.prepare(request);
    ASSERT_TRUE(plan.accepted);

    const RenderResult result = agent.render_mock(request, plan);
    EXPECT_TRUE(result.success);
    EXPECT_TRUE(result.is_mock);
    EXPECT_EQ(result.model_id, "MOCK_ONLY");
    EXPECT_EQ(result.adapter_id, "or.mock-render.v1");
}

TEST(Agent, BlocksLiveRendering) {
    auto request = valid_request();
    request.mock_mode_allowed = false;
    GraphicDesignAgent agent(std::make_shared<MockRenderAdapter>());

    EXPECT_FALSE(agent.prepare(request).accepted);
}

TEST(Agent, RejectsInvalidMockRequest) {
    const MockRenderAdapter renderer;
    const RenderRequest request{
        "",
        {},
        {0, 0, 0}};
    const RenderResult result = renderer.render(request);

    EXPECT_FALSE(result.success);
    EXPECT_TRUE(result.is_mock);
    EXPECT_EQ(result.error_code, "MOCK_INVALID_REQUEST");
}
