#include "MainView.h"
#include "../lookandfeel/DesignSystem.h"

namespace daw::ui::views
{

MainView::MainView(std::shared_ptr<daw::audio::engine::EngineContext> engineContext)
    : engineContext(engineContext)
    , projectModel(std::make_shared<daw::project::ProjectModel>())
    , transportBar(engineContext)
    , browserPanel(projectModel, engineContext)
    , arrangeView(projectModel, engineContext)
    , inspectorPanel(projectModel, engineContext)
    , mixerView(engineContext, projectModel)
{
    setupUI();
    
    // Initialize engine (will be done when window is shown)
    // engineContext->initialise() is called from App after window creation
}

void MainView::setupUI()
{
    addAndMakeVisible(transportBar);
    addAndMakeVisible(browserPanel);
    addAndMakeVisible(arrangeView);
    addAndMakeVisible(inspectorPanel);
    addAndMakeVisible(mixerView);
    
    // Listen to project model changes
    if (projectModel != nullptr)
    {
        projectModel->addModelListener([this] { refreshViews(); });
    }
}

void MainView::refreshViews()
{
    arrangeView.refresh();
    inspectorPanel.refresh();
    mixerView.refreshStrips();
}

void MainView::paint(juce::Graphics& g)
{
    using namespace daw::ui::lookandfeel::DesignSystem;
    
    g.fillAll(juce::Colour(Colors::background));
}

void MainView::resized()
{
    using namespace daw::ui::lookandfeel::DesignSystem;
    
    auto bounds = getLocalBounds();
    
    // Top: TransportBar
    const auto transportHeight = 60;
    transportBar.setBounds(bounds.removeFromTop(transportHeight));
    
    // Bottom: MixerView
    const auto mixerHeight = 200;
    mixerView.setBounds(bounds.removeFromBottom(mixerHeight));
    
    // Left: BrowserPanel
    const auto browserWidth = 200;
    browserPanel.setBounds(bounds.removeFromLeft(browserWidth));
    
    // Right: InspectorPanel
    const auto inspectorWidth = 250;
    inspectorPanel.setBounds(bounds.removeFromRight(inspectorWidth));
    
    // Center: ArrangeView
    arrangeView.setBounds(bounds);
}

} // namespace daw::ui::views

