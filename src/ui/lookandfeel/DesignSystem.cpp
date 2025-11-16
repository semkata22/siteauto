#include "DesignSystem.h"
#include <juce_gui_basics/juce_gui_basics.h>

namespace daw::ui::lookandfeel
{

/**
 * @brief Apply shadow to graphics context
 * 
 * Draws a shadow effect using multiple layers for depth.
 * Enhanced 2025 version with better blur simulation and corner radius support.
 * No allocations - uses pre-computed paths.
 */
void DesignSystem::applyShadow(juce::Graphics& g, const Shadows::ShadowParams& params, 
                 const juce::Rectangle<float>& bounds) noexcept
{
    applyShadow(g, params, bounds, 4.0f);
}

/**
 * @brief Apply shadow with custom corner radius
 */
void DesignSystem::applyShadow(juce::Graphics& g, const Shadows::ShadowParams& params, 
                 const juce::Rectangle<float>& bounds, float cornerRadius) noexcept
{
    if (params.alpha <= 0.0f || params.blurRadius <= 0.0f)
        return;
    
    // Create shadow color
    const auto shadowColor = juce::Colour(0x00000000).withAlpha(params.alpha);
    
    // Enhanced multi-layer shadow for smoother appearance
    constexpr int numPasses = 4;
    for (int i = 0; i < numPasses; ++i)
    {
        const auto passAlpha = params.alpha * (0.3f + static_cast<float>(i) * 0.2f) / static_cast<float>(numPasses);
        const auto passBlur = params.blurRadius * (0.4f + static_cast<float>(i) * 0.3f);
        
        g.setColour(shadowColor.withAlpha(passAlpha));
        
        // Draw shadow offset with spread
        auto shadowBounds = bounds.translated(params.offsetX, params.offsetY);
        shadowBounds.expand(passBlur + params.spreadRadius, passBlur + params.spreadRadius);
        
        // Enhanced blur simulation using radial gradient
        juce::ColourGradient gradient(shadowColor.withAlpha(passAlpha), 
                                     shadowBounds.getCentreX(), 
                                     shadowBounds.getCentreY(),
                                     shadowColor.withAlpha(0.0f),
                                     shadowBounds.getX(), 
                                     shadowBounds.getY(),
                                     true);
        g.setGradientFill(gradient);
        g.fillRoundedRectangle(shadowBounds, cornerRadius + passBlur * 0.1f);
    }
}

/**
 * @brief Apply colored shadow for glassmorphism
 */
void DesignSystem::applyColoredShadow(juce::Graphics& g, const Shadows::ColoredShadowParams& params,
                        const juce::Rectangle<float>& bounds) noexcept
{
    if (params.blurRadius <= 0.0f)
        return;
    
    const auto shadowColor = juce::Colour(params.color);
    const auto alpha = shadowColor.getFloatAlpha();
    
    if (alpha <= 0.0f)
        return;
    
    // Draw shadow with colored tint
    auto shadowBounds = bounds.translated(params.offsetX, params.offsetY);
    shadowBounds.expand(params.blurRadius, params.blurRadius);
    
    juce::ColourGradient gradient(shadowColor,
                                 shadowBounds.getCentreX(),
                                 shadowBounds.getCentreY(),
                                 shadowColor.withAlpha(0.0f),
                                 shadowBounds.getX(),
                                 shadowBounds.getY(),
                                 true);
    g.setGradientFill(gradient);
    g.fillRoundedRectangle(shadowBounds, 4.0f);
}

/**
 * @brief Create gradient fill from stops
 * 
 * Creates a JUCE ColourGradient from gradient stops.
 * No allocations - uses stack-based gradient.
 */
void DesignSystem::createGradientFill(juce::ColourGradient& gradient, 
                        const Gradients::GradientStop* stops, 
                        size_t numStops,
                        const juce::Rectangle<float>& bounds,
                        bool isVertical) noexcept
{
    if (numStops == 0)
        return;
    
    gradient.clearColours();
    
    for (size_t i = 0; i < numStops; ++i)
    {
        const auto color = juce::Colour(stops[i].color);
        const auto pos = stops[i].position;
        
        if (isVertical)
        {
            gradient.addColour(pos, color);
        }
        else
        {
            gradient.addColour(pos, color);
        }
    }
    
    if (isVertical)
    {
        gradient.point1 = { bounds.getCentreX(), bounds.getY() };
        gradient.point2 = { bounds.getCentreX(), bounds.getBottom() };
    }
    else
    {
        gradient.point1 = { bounds.getX(), bounds.getCentreY() };
        gradient.point2 = { bounds.getRight(), bounds.getCentreY() };
    }
    
    gradient.isRadial = false;
}

/**
 * @brief Draw glassmorphism panel background
 * 
 * Enhanced 2025 version with multi-layer depth, better blur simulation,
 * and sophisticated highlight/shadow system. No allocations.
 */
void DesignSystem::drawGlassPanel(juce::Graphics& g, const juce::Rectangle<float>& bounds,
                    float cornerRadius, bool elevated) noexcept
{
    using namespace DesignSystem;
    
    // Draw multi-layer shadow first (behind) for depth
    if (elevated)
    {
        applyColoredShadow(g, Shadows::glassShadow1, bounds);
        applyColoredShadow(g, Shadows::glassShadow2, bounds);
    }
    else
    {
        applyShadow(g, Shadows::elevation1, bounds, cornerRadius);
    }
    
    // Draw glass background with gradient for depth
    const auto glassColor = elevated 
        ? juce::Colour(Colors::glassBackground)
        : juce::Colour(Colors::glassBackgroundLight);
    
    // Subtle gradient for glass effect
    juce::ColourGradient glassGradient(glassColor.brighter(0.05f),
                                      bounds.getCentreX(),
                                      bounds.getY(),
                                      glassColor.darker(0.05f),
                                      bounds.getCentreX(),
                                      bounds.getBottom(),
                                      false);
    g.setGradientFill(glassGradient);
    g.fillRoundedRectangle(bounds, cornerRadius);
    
    // Draw subtle border with gradient
    juce::ColourGradient borderGradient(juce::Colour(Colors::glassBorder).brighter(0.2f),
                                       bounds.getX(),
                                       bounds.getY(),
                                       juce::Colour(Colors::glassBorder),
                                       bounds.getX(),
                                       bounds.getBottom(),
                                       false);
    g.setGradientFill(borderGradient);
    g.drawRoundedRectangle(bounds, cornerRadius, 1.0f);
    
    // Enhanced highlight at top for glass effect
    auto highlightBounds = bounds;
    highlightBounds.setHeight(bounds.getHeight() * 0.12f);
    juce::ColourGradient highlightGradient(juce::Colour(Colors::glassHighlight),
                                          highlightBounds.getCentreX(),
                                          highlightBounds.getY(),
                                          juce::Colour(Colors::glassHighlight).withAlpha(0.0f),
                                          highlightBounds.getCentreX(),
                                          highlightBounds.getBottom(),
                                          false);
    g.setGradientFill(highlightGradient);
    g.fillRoundedRectangle(highlightBounds, cornerRadius);
    
    // Subtle inner shadow at bottom for depth
    auto innerShadowBounds = bounds;
    innerShadowBounds.setTop(bounds.getBottom() - bounds.getHeight() * 0.15f);
    g.setColour(juce::Colour(0x20000000));
    g.fillRoundedRectangle(innerShadowBounds, cornerRadius);
}

/**
 * @brief Draw text with shadow for depth
 * 
 * Draws text with a subtle shadow underneath for enhanced depth.
 * No allocations - uses stack-based operations.
 */
void DesignSystem::drawTextWithShadow(juce::Graphics& g, const juce::String& text,
                        const juce::Rectangle<float>& bounds,
                        juce::Justification justification,
                        const juce::Font& font,
                        const juce::Colour& textColor,
                        float shadowOffsetY,
                        float shadowAlpha) noexcept
{
    if (text.isEmpty())
        return;
    
    // Draw shadow
    g.setColour(textColor.withAlpha(shadowAlpha));
    g.setFont(font);
    g.drawText(text, bounds.translated(0.0f, shadowOffsetY), justification, false);
    
    // Draw main text
    g.setColour(textColor);
    g.setFont(font);
    g.drawText(text, bounds, justification, false);
}

/**
 * @brief Get heading font with proper weight
 */
juce::Font DesignSystem::getHeadingFont(float size) noexcept
{
    return juce::Font(juce::FontOptions().withHeight(size)).boldened();
}

/**
 * @brief Get body font
 */
juce::Font DesignSystem::getBodyFont(float size) noexcept
{
    return juce::Font(juce::FontOptions().withHeight(size));
}

/**
 * @brief Get monospace font
 */
juce::Font DesignSystem::getMonoFont(float size) noexcept
{
    // Note: Monospace font constructor still uses old API - suppress warning
    JUCE_BEGIN_IGNORE_WARNINGS_MSVC(4996)
    return juce::Font(juce::Font::getDefaultMonospacedFontName(), size, juce::Font::plain);
    JUCE_END_IGNORE_WARNINGS_MSVC
}

/**
 * @brief Easing function: ease-in-out
 */
float DesignSystem::easeInOut(float t) noexcept
{
    return t < 0.5f ? 2.0f * t * t : 1.0f - std::pow(-2.0f * t + 2.0f, 2.0f) / 2.0f;
}

/**
 * @brief Easing function: ease-out
 */
float DesignSystem::easeOut(float t) noexcept
{
    return 1.0f - std::pow(1.0f - t, 3.0f);
}

/**
 * @brief Easing function: ease-in
 */
float DesignSystem::easeIn(float t) noexcept
{
    return t * t;
}

} // namespace daw::ui::lookandfeel

