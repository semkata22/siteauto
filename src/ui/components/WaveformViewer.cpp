#include "WaveformViewer.h"

namespace daw::ui::components
{

WaveformViewer::WaveformViewer()
{
    // Generate placeholder waveform data (sine wave)
    waveformData.resize(200);
    for (size_t i = 0; i < waveformData.size(); ++i)
    {
        waveformData[i] = std::sin(static_cast<float>(i) * 0.1f);
    }
}

void WaveformViewer::paint(juce::Graphics& g)
{
    using namespace daw::ui::lookandfeel::DesignSystem;
    
    // Fill background
    g.fillAll(juce::Colour(Colors::surface));
    
    // Draw border
    g.setColour(juce::Colour(Colors::primary).withAlpha(0.3f));
    g.drawRect(getLocalBounds(), 1);
    
    // Draw waveform
    drawWaveform(g);
    
    // Draw label
    g.setColour(juce::Colour(Colors::textSecondary));
    g.setFont(juce::FontOptions().withHeight(static_cast<float>(daw::ui::lookandfeel::DesignSystem::Typography::body)));
    g.drawText("Waveform Viewer", getLocalBounds().removeFromTop(20),
               juce::Justification::centredLeft, false);
}

void WaveformViewer::resized()
{
    // Component layout (if needed)
}

void WaveformViewer::drawWaveform(juce::Graphics& g)
{
    using namespace daw::ui::lookandfeel::DesignSystem;
    
    if (waveformData.empty())
        return;
    
    auto bounds = getLocalBounds().reduced(10, 30).toFloat();
    auto width = bounds.getWidth();
    auto height = bounds.getHeight();
    auto centerY = bounds.getCentreY();
    
    juce::Path waveformPath;
    waveformPath.startNewSubPath(bounds.getX(), centerY);
    
    for (size_t i = 0; i < waveformData.size(); ++i)
    {
        auto x = bounds.getX() + (static_cast<float>(i) / static_cast<float>(waveformData.size() - 1)) * width;
        auto y = centerY - waveformData[i] * height * 0.4f;
        
        if (i == 0)
            waveformPath.startNewSubPath(x, y);
        else
            waveformPath.lineTo(x, y);
    }
    
    g.setColour(juce::Colour(Colors::primary));
    g.strokePath(waveformPath, juce::PathStrokeType(2.0f));
}

} // namespace daw::ui::components

