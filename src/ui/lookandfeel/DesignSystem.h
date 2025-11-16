#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace daw::ui::lookandfeel
{

/**
 * @brief Design system constants
 * 
 * Centralized design tokens: colors, typography, spacing, radii, shadows
 * Follows DAW_DEV_RULES: single design system, no magic numbers
 */
namespace DesignSystem
{
    namespace Colors
    {
        // Base colors - 2025 refined palette
        constexpr unsigned int background = 0xff0f0f0f;           // Deeper black
        constexpr unsigned int surface = 0xff1e1e1e;               // Richer dark gray
        constexpr unsigned int surfaceElevated = 0xff2a2a2a;       // Elevated surface
        constexpr unsigned int surface0 = 0xff0f0f0f;               // Flat (background)
        constexpr unsigned int surface1 = 0xff1a1a1a;               // Elevation 1
        constexpr unsigned int surface2 = 0xff1e1e1e;               // Elevation 2
        constexpr unsigned int surface3 = 0xff252525;               // Elevation 3
        constexpr unsigned int surface4 = 0xff2a2a2a;               // Elevation 4
        
        // Primary colors - Modern cyan
        constexpr unsigned int primary = 0xff00d4ff;               // Brighter cyan
        constexpr unsigned int primaryHover = 0xff33e0ff;         // Hover state
        constexpr unsigned int primaryPressed = 0xff00b8d9;        // Pressed state
        constexpr unsigned int primaryLight = 0xff66ebff;         // Light variant
        constexpr unsigned int primaryDark = 0xff0099cc;          // Dark variant
        
        // Secondary colors
        constexpr unsigned int secondary = 0xff666666;
        constexpr unsigned int secondaryHover = 0xff777777;
        constexpr unsigned int secondaryPressed = 0xff555555;
        
        // Text colors - Softer appearance
        constexpr unsigned int text = 0xffffffff;                   // Full white
        constexpr unsigned int textSoft = 0xfff2f2f2;              // Softer white (0.95 alpha equivalent)
        constexpr unsigned int textSecondary = 0xffb3b3b3;          // Improved contrast
        constexpr unsigned int textTertiary = 0xff888888;          // Tertiary text
        constexpr unsigned int textDisabled = 0xff555555;
        
        // Semantic colors - Enhanced saturation
        constexpr unsigned int accent = 0xff00ffb3;                 // Vibrant teal
        constexpr unsigned int accentHover = 0xff33ffc2;            // Accent hover
        constexpr unsigned int accentPressed = 0xff00cc8f;          // Accent pressed
        constexpr unsigned int danger = 0xffff5555;                 // Softer red
        constexpr unsigned int dangerHover = 0xffff7777;
        constexpr unsigned int dangerPressed = 0xffcc3333;
        constexpr unsigned int success = 0xff55ff55;                // Softer green
        constexpr unsigned int warning = 0xffffbb33;               // Softer orange
        constexpr unsigned int error = 0xffff5555;
        
        // UI state colors
        constexpr unsigned int hover = 0xff2a2a2a;                  // Enhanced hover
        constexpr unsigned int hoverLight = 0xff333333;             // Light hover
        constexpr unsigned int selected = 0xff005577;               // Enhanced selection
        constexpr unsigned int selectedHover = 0xff006688;           // Selected hover
        constexpr unsigned int active = 0xff0077aa;                 // Active state
        constexpr unsigned int outline = 0xff3a3a3a;                // Subtle outline
        constexpr unsigned int outlineFocus = 0xff00d4ff;           // Focus outline
        constexpr unsigned int divider = 0xff2a2a2a;                // Divider lines
        
        // Glassmorphism colors
        constexpr unsigned int glassBackground = 0xcc1e1e1e;        // Semi-transparent (0.8 alpha)
        constexpr unsigned int glassBackgroundLight = 0x992a2a2a;  // Lighter glass (0.6 alpha)
        constexpr unsigned int glassBorder = 0x4dffffff;           // Subtle border (0.3 alpha)
        constexpr unsigned int glassShadow = 0x80000000;            // Glass shadow (0.5 alpha)
        constexpr unsigned int glassHighlight = 0x33ffffff;         // Glass highlight (0.2 alpha)
        
        // Meter colors - Enhanced gradients
        constexpr unsigned int meterBackground = 0xff0f0f0f;
        constexpr unsigned int meterNormal = 0xff00ff88;            // Softer green
        constexpr unsigned int meterNormalStart = 0xff00ff88;       // Gradient start
        constexpr unsigned int meterNormalEnd = 0xff00cc66;          // Gradient end
        constexpr unsigned int meterWarning = 0xffffcc00;           // Softer yellow
        constexpr unsigned int meterWarningStart = 0xffffcc00;
        constexpr unsigned int meterWarningEnd = 0xffff9900;
        constexpr unsigned int meterDanger = 0xffff4444;            // Softer red
        constexpr unsigned int meterDangerStart = 0xffff4444;
        constexpr unsigned int meterDangerEnd = 0xffff0000;
        
        // Gradient stops for buttons and accents
        constexpr unsigned int gradientPrimaryStart = 0xff00d4ff;
        constexpr unsigned int gradientPrimaryEnd = 0xff0099cc;
        constexpr unsigned int gradientAccentStart = 0xff00ffb3;
        constexpr unsigned int gradientAccentEnd = 0xff00cc88;
    }

    namespace Typography
    {
        constexpr float heading1 = 24.0f;
        constexpr float heading2 = 20.0f;
        constexpr float heading3 = 18.0f;
        constexpr float body = 14.0f;
        constexpr float bodySmall = 12.0f;
        constexpr float caption = 11.0f;
        constexpr float mono = 13.0f;
    }

    namespace Spacing
    {
        constexpr int unit = 8;
        constexpr int xsmall = unit / 2;  // 4
        constexpr int small = unit;       // 8
        constexpr int medium = unit * 2;  // 16
        constexpr int large = unit * 3;   // 24
        constexpr int xlarge = unit * 4;   // 32
        constexpr int xxlarge = unit * 6;  // 48
    }

    namespace Radii
    {
        constexpr float none = 0.0f;
        constexpr float small = 2.0f;
        constexpr float medium = 4.0f;
        constexpr float large = 8.0f;
        constexpr float xlarge = 12.0f;
    }

    namespace Shadows
    {
        // Shadow parameters: offsetX, offsetY, blurRadius, spreadRadius, alpha
        struct ShadowParams
        {
            float offsetX;
            float offsetY;
            float blurRadius;
            float spreadRadius;
            float alpha;
        };
        
        // Elevation-based shadow system
        constexpr ShadowParams elevation0 = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };      // No shadow (flat)
        constexpr ShadowParams elevation1 = { 0.0f, 1.0f, 2.0f, 0.0f, 0.2f };     // Subtle (buttons, small panels)
        constexpr ShadowParams elevation2 = { 0.0f, 2.0f, 4.0f, 0.0f, 0.3f };     // Panel (cards, dialogs)
        constexpr ShadowParams elevation3 = { 0.0f, 4.0f, 8.0f, 0.0f, 0.4f };      // Dialog (modals, popups)
        constexpr ShadowParams elevation4 = { 0.0f, 8.0f, 16.0f, 0.0f, 0.5f };    // Modal (top-level dialogs)
        
        // Legacy aliases for backward compatibility
        constexpr ShadowParams small = elevation1;
        constexpr ShadowParams medium = elevation2;
        constexpr ShadowParams large = elevation3;
        
        // Colored shadows for glassmorphism
        struct ColoredShadowParams
        {
            float offsetX;
            float offsetY;
            float blurRadius;
            float spreadRadius;
            unsigned int color;  // ARGB color
        };
        
        constexpr ColoredShadowParams glassShadow1 = { 0.0f, 2.0f, 8.0f, 0.0f, 0x40000000 };
        constexpr ColoredShadowParams glassShadow2 = { 0.0f, 4.0f, 16.0f, 0.0f, 0x60000000 };
        constexpr ColoredShadowParams glassShadow3 = { 0.0f, 8.0f, 24.0f, 0.0f, 0x80000000 };
    }
    
    namespace Animation
    {
        // Timing constants (milliseconds)
        constexpr int fast = 150;      // Fast micro-interactions
        constexpr int normal = 250;    // Standard transitions
        constexpr int slow = 400;      // Slow, deliberate animations
        
        // Easing function types (for reference, actual easing done via ComponentAnimator)
        enum class EasingType
        {
            Linear,
            EaseIn,
            EaseOut,
            EaseInOut
        };
    }
    
    namespace Gradients
    {
        // Gradient definitions for common use cases
        struct GradientStop
        {
            float position;  // 0.0 to 1.0
            unsigned int color;  // ARGB
        };
        
        // Primary button gradient
        constexpr GradientStop primaryButtonStops[] = {
            { 0.0f, Colors::gradientPrimaryStart },
            { 1.0f, Colors::gradientPrimaryEnd }
        };
        
        // Accent button gradient
        constexpr GradientStop accentButtonStops[] = {
            { 0.0f, Colors::gradientAccentStart },
            { 1.0f, Colors::gradientAccentEnd }
        };
        
        // Meter gradient (normal)
        constexpr GradientStop meterNormalStops[] = {
            { 0.0f, Colors::meterNormalStart },
            { 1.0f, Colors::meterNormalEnd }
        };
        
        // Meter gradient (warning)
        constexpr GradientStop meterWarningStops[] = {
            { 0.0f, Colors::meterWarningStart },
            { 1.0f, Colors::meterWarningEnd }
        };
        
        // Meter gradient (danger)
        constexpr GradientStop meterDangerStops[] = {
            { 0.0f, Colors::meterDangerStart },
            { 1.0f, Colors::meterDangerEnd }
        };
    }
    
    // Utility functions (implemented in DesignSystem.cpp)
    void applyShadow(juce::Graphics& g, const Shadows::ShadowParams& params,
                     const juce::Rectangle<float>& bounds) noexcept;
    
    void applyShadow(juce::Graphics& g, const Shadows::ShadowParams& params,
                     const juce::Rectangle<float>& bounds, float cornerRadius) noexcept;
    
    void applyColoredShadow(juce::Graphics& g, const Shadows::ColoredShadowParams& params,
                            const juce::Rectangle<float>& bounds) noexcept;
    
    void createGradientFill(juce::ColourGradient& gradient,
                            const Gradients::GradientStop* stops,
                            size_t numStops,
                            const juce::Rectangle<float>& bounds,
                            bool isVertical) noexcept;
    
    void drawGlassPanel(juce::Graphics& g, const juce::Rectangle<float>& bounds,
                        float cornerRadius, bool elevated) noexcept;
    
    // Typography utilities
    juce::Font getHeadingFont(float size) noexcept;
    juce::Font getBodyFont(float size) noexcept;
    juce::Font getMonoFont(float size) noexcept;
    
    // Animation helpers
    float easeInOut(float t) noexcept;
    float easeOut(float t) noexcept;
    float easeIn(float t) noexcept;
    
    // Text rendering with shadow
    void drawTextWithShadow(juce::Graphics& g, const juce::String& text,
                            const juce::Rectangle<float>& bounds,
                            juce::Justification justification,
                            const juce::Font& font,
                            const juce::Colour& textColor,
                            float shadowOffsetY = 1.0f,
                            float shadowAlpha = 0.3f) noexcept;
}

} // namespace daw::ui::lookandfeel

