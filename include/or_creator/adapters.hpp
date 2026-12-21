#pragma once

#include "or_creator/domain.hpp"

#include <string>

namespace or_creator {

struct RenderRequest {
    std::string job_id;
    PromptManifest prompt;
    Canvas canvas;
};

struct RenderResult {
    bool success{false};
    bool is_mock{true};
    std::string adapter_id;
    std::string model_id;
    std::string output_reference;
    std::string receipt_id;
    std::string error_code;
    std::string error_message;
};

class IRenderingAdapter {
public:
    virtual ~IRenderingAdapter() = default;
    [[nodiscard]] virtual RenderResult render(const RenderRequest& request) const = 0;
    [[nodiscard]] virtual std::string adapter_id() const = 0;
};

class MockRenderAdapter final : public IRenderingAdapter {
public:
    [[nodiscard]] RenderResult render(const RenderRequest& request) const override;
    [[nodiscard]] std::string adapter_id() const override;
};

} // namespace or_creator
