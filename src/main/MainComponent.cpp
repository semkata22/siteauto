#include "MainComponent.h"

namespace daw
{

MainComponent::MainComponent()
    : titleLabel("titleLabel", "DAW Project")
{
    setupUI();
    applyDesignSystem();
}

MainComponent::~MainComponent()
{
    setLookAndFeel(nullptr);
}

void MainComponent::setupUI()
{
    lookAndFeel = std::make_unique<daw::ui::lookandfeel::CustomLookAndFeel>();
    setLookAndFeel(lookAndFeel.get());
    
    // Setup title
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setFont(juce::FontOptions().withHeight(static_cast<float>(daw::ui::lookandfeel::DesignSystem::Typography::heading1)));
    addAndMakeVisible(titleLabel);
    
    // Add components
    addAndMakeVisible(waveformViewer);
    addAndMakeVisible(controlPanel);
}

void MainComponent::applyDesignSystem()
{
    using namespace daw::ui::lookandfeel::DesignSystem;
    
    // Apply design system colors
    setColour(juce::DocumentWindow::backgroundColourId, 
              juce::Colour(Colors::background));
}

void MainComponent::paint(juce::Graphics& g)
{
    using namespace daw::ui::lookandfeel::DesignSystem;
    
    // Fill background with design system color
    g.fillAll(juce::Colour(Colors::background));
    
    // Draw header area
    auto headerBounds = getLocalBounds().removeFromTop(60);
    g.setColour(juce::Colour(Colors::surface));
    g.fillRect(headerBounds);
    
    // Draw border
    g.setColour(juce::Colour(Colors::primary).withAlpha(0.3f));
    g.drawRect(headerBounds, 1);
}

void MainComponent::resized()
{
    using namespace daw::ui::lookandfeel::DesignSystem;
    
    auto bounds = getLocalBounds();
    const auto margin = Spacing::medium;
    
    // Header area
    auto headerBounds = bounds.removeFromTop(60);
    titleLabel.setBounds(headerBounds.reduced(margin));
    
    // Main content area
    bounds.reduce(margin, margin);
    
    // Split into waveform (70%) and controls (30%)
    auto waveformBounds = bounds.removeFromLeft(static_cast<int>(bounds.getWidth() * 0.7f));
    auto controlBounds = bounds;
    
    // Set bounds for components (they're now JUCE Components)
    waveformViewer.setBounds(waveformBounds);
    controlPanel.setBounds(controlBounds);
}

} // namespace daw

