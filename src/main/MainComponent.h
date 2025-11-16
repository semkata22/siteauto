#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../ui/lookandfeel/CustomLookAndFeel.h"
#include "../ui/lookandfeel/DesignSystem.h"
#include "../ui/components/WaveformViewer.h"
#include "../ui/components/ControlPanel.h"

namespace daw
{

/**
 * @brief Main window component for the DAW
 * 
 * Follows DAW_DEV_RULES: responsive, dockable, professional UX
 */
class MainComponent : public juce::Component
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    std::unique_ptr<daw::ui::lookandfeel::CustomLookAndFeel> lookAndFeel;
    
    // UI Components
    daw::ui::components::WaveformViewer waveformViewer;
    daw::ui::components::ControlPanel controlPanel;
    
    // Header
    juce::Label titleLabel;
    
    void setupUI();
    void applyDesignSystem();
};

} // namespace daw

