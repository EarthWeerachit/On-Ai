#include "or_creator/adapters.hpp"

namespace or_creator {

std::string MockRenderAdapter::adapter_id() const {
    return "or.mock-render.v1";
}

RenderResult MockRenderAdapter::render(const RenderRequest& request) const {
    RenderResult result;
    result.is_mock = true;
    result.adapter_id = adapter_id();
    result.model_id = "MOCK_ONLY";

    if (request.job_id.empty() ||
        request.prompt.prompt_id.empty() ||
        request.canvas.width == 0 ||
        request.canvas.height == 0) {
        result.error_code = "MOCK_INVALID_REQUEST";
        result.error_message =
            "job_id, prompt_id and valid canvas are required";
        return result;
    }

    result.success = true;
    result.output_reference =
        "mock://" + request.job_id + "/preview-fixture";
    result.receipt_id = "mock-receipt:" + request.job_id;
    return result;
}

} // namespace or_creator
