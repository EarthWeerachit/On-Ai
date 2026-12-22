#import "OrCreatorBridge.h"

#include "or_creator/agent.hpp"

#include <memory>
@implementation OrCreatorBridge

- (NSString *)mockReceipt:(NSString *)jobID {
    const char *jobIDBytes = jobID.UTF8String;
    if (jobIDBytes == nullptr || jobIDBytes[0] == '\0') {
        return @"";
    }

    or_creator::DesignJobRequest request;
    request.job_id = jobIDBytes;
    request.brief.project_name = "Or AI Agent iOS preview";
    request.brief.design_goal = "Validate the local mock-render flow";
    request.brief.target_audience = "App smoke test";
    request.brief.canvas = {1024, 1024, 72};
    request.brief.language = "en";
    request.brief.key_message = "Mock output only";
    request.brief.approval_owner = "local-preview";
    request.brief.brand_guide_reference = "NO_BRAND_GUIDE";
    request.direction = {
        "simple geometric composition",
        "clean",
        "centered",
        "headline first"
    };

    auto renderer = std::make_shared<or_creator::MockRenderAdapter>();
    const or_creator::GraphicDesignAgent agent(renderer);
    const or_creator::DesignJobPlan plan = agent.prepare(request);
    if (!plan.accepted) {
        return @"";
    }

    const or_creator::RenderResult result = agent.render_mock(request, plan);
    if (!result.success) {
        return @"";
    }

    NSString *receipt =
        [NSString stringWithUTF8String:result.receipt_id.c_str()];
    return receipt != nil ? receipt : @"";
}

@end
