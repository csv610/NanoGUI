#include <gtest/gtest.h>
#include <nanogui/nanogui.h>
#include <Eigen/Dense>

using namespace nanogui;

TEST(LayoutTest, BoxLayoutBasics) {
    ref<BoxLayout> layout = new BoxLayout(Orientation::Horizontal, Alignment::Middle, 10, 5);

    EXPECT_EQ(layout->orientation(), Orientation::Horizontal);
    EXPECT_EQ(layout->alignment(), Alignment::Middle);
    EXPECT_EQ(layout->margin(), 10);
    EXPECT_EQ(layout->spacing(), 5);
}

TEST(LayoutTest, GridLayoutBasics) {
    ref<GridLayout> layout = new GridLayout(Orientation::Horizontal, 3, Alignment::Middle, 5, 5);

    EXPECT_EQ(layout->orientation(), Orientation::Horizontal);
    EXPECT_EQ(layout->resolution(), 3);
    EXPECT_EQ(layout->alignment(0, 0), Alignment::Middle);
    EXPECT_EQ(layout->spacing(0), 5);
}

TEST(LayoutTest, GridLayoutRowColCount) {
    ref<GridLayout> layout = new GridLayout(Orientation::Horizontal, 2, Alignment::Middle, 5, 5);

    EXPECT_EQ(layout->resolution(), 2);

    layout->setResolution(4);
    EXPECT_EQ(layout->resolution(), 4);
}

TEST(WidgetTest, WidgetBasics) {
    ref<Widget> widget = new Widget(nullptr);

    EXPECT_EQ(widget->position(), Vector2i::Zero());
    EXPECT_EQ(widget->size(), Vector2i::Zero());
    EXPECT_EQ(widget->fixedSize(), Vector2i::Zero());

    widget->setPosition(Vector2i(100, 200));
    widget->setSize(Vector2i(300, 400));
    widget->setFixedSize(Vector2i(150, 200));

    EXPECT_EQ(widget->position(), Vector2i(100, 200));
    EXPECT_EQ(widget->size(), Vector2i(300, 400));
    EXPECT_EQ(widget->fixedSize(), Vector2i(150, 200));
}

TEST(WidgetTest, WidgetVisibility) {
    ref<Widget> widget = new Widget(nullptr);

    EXPECT_TRUE(widget->visible());

    widget->setVisible(false);
    EXPECT_FALSE(widget->visible());

    widget->setVisible(true);
    EXPECT_TRUE(widget->visible());
}

TEST(WidgetTest, WidgetEnabled) {
    ref<Widget> widget = new Widget(nullptr);

    EXPECT_TRUE(widget->enabled());

    widget->setEnabled(false);
    EXPECT_FALSE(widget->enabled());

    widget->setEnabled(true);
    EXPECT_TRUE(widget->enabled());
}

TEST(ColorTest, ColorConstructors) {
    Color c1(1.0f, 0.5f, 0.25f, 0.75f);
    EXPECT_FLOAT_EQ(c1.r(), 1.0f);
    EXPECT_FLOAT_EQ(c1.g(), 0.5f);
    EXPECT_FLOAT_EQ(c1.b(), 0.25f);
    EXPECT_FLOAT_EQ(c1.w(), 0.75f);

    Color c2(0.5f, 1.0f);
    EXPECT_FLOAT_EQ(c2.r(), 0.5f);
    EXPECT_FLOAT_EQ(c2.g(), 0.5f);
    EXPECT_FLOAT_EQ(c2.b(), 0.5f);
    EXPECT_FLOAT_EQ(c2.w(), 1.0f);
}

TEST(ColorTest, ColorOperations) {
    Color c1(1.0f, 0.0f, 0.0f, 1.0f);
    Color c2(0.0f, 1.0f, 0.0f, 1.0f);

    Color sum = c1 + c2;
    EXPECT_FLOAT_EQ(sum.r(), 1.0f);
    EXPECT_FLOAT_EQ(sum.g(), 1.0f);
    EXPECT_FLOAT_EQ(sum.b(), 0.0f);

    Color diff = c1 - c2;
    EXPECT_FLOAT_EQ(diff.r(), 1.0f);
    EXPECT_FLOAT_EQ(diff.g(), -1.0f);
}

TEST(TextBoxTest, TextBoxBasics) {
    ref<TextBox> textbox = new TextBox(nullptr);

    EXPECT_EQ(textbox->value(), "Untitled");
    EXPECT_EQ(textbox->defaultValue(), "");
    EXPECT_EQ(textbox->placeholder(), "");

    textbox->setValue("Hello, World!");
    textbox->setDefaultValue("default");
    textbox->setPlaceholder("Enter text...");

    EXPECT_EQ(textbox->value(), "Hello, World!");
    EXPECT_EQ(textbox->defaultValue(), "default");
    EXPECT_EQ(textbox->placeholder(), "Enter text...");
}

TEST(SliderTest, SliderBasics) {
    ref<Slider> slider = new Slider(nullptr);

    EXPECT_FLOAT_EQ(slider->value(), 0.0f);
    EXPECT_FLOAT_EQ(slider->range().first, 0.0f);
    EXPECT_FLOAT_EQ(slider->range().second, 1.0f);

    slider->setValue(0.5f);
    slider->setRange({0.0f, 100.0f});

    EXPECT_FLOAT_EQ(slider->value(), 0.5f);
    EXPECT_FLOAT_EQ(slider->range().first, 0.0f);
    EXPECT_FLOAT_EQ(slider->range().second, 100.0f);
}

TEST(ButtonTest, ButtonBasics) {
    ref<Button> button = new Button(nullptr);

    EXPECT_FALSE(button->pushed());
    EXPECT_EQ(button->flags(), (int) Button::NormalButton);

    button->setPushed(true);
    EXPECT_TRUE(button->pushed());

    button->setFlags(Button::ToggleButton);
    EXPECT_EQ(button->flags(), (int) Button::ToggleButton);
}

TEST(CheckBoxTest, CheckBoxBasics) {
    ref<CheckBox> checkbox = new CheckBox(nullptr);

    EXPECT_FALSE(checkbox->checked());

    checkbox->setChecked(true);
    EXPECT_TRUE(checkbox->checked());

    checkbox->setChecked(false);
    EXPECT_FALSE(checkbox->checked());
}

TEST(LabelTest, LabelBasics) {
    ref<Label> label = new Label(nullptr, "Initial");

    EXPECT_EQ(label->caption(), "Initial");
    
    label->setCaption("Hello, World!");
    EXPECT_EQ(label->caption(), "Hello, World!");
}

TEST(ProgressBarTest, ProgressBarBasics) {
    ref<ProgressBar> progress = new ProgressBar(nullptr);

    EXPECT_FLOAT_EQ(progress->value(), 0.0f);

    progress->setValue(0.5f);
    EXPECT_FLOAT_EQ(progress->value(), 0.5f);
}

TEST(WindowTest, WindowBasics) {
    ref<Window> window = new Window(nullptr, "Test Window");

    EXPECT_EQ(window->title(), "Test Window");
    EXPECT_FALSE(window->modal());

    window->setTitle("New Title");
    window->setModal(true);

    EXPECT_EQ(window->title(), "New Title");
    EXPECT_TRUE(window->modal());
}

TEST(StackedWidgetTest, StackedWidgetBasics) {
    ref<StackedWidget> stacked = new StackedWidget(nullptr);

    EXPECT_EQ(stacked->selectedIndex(), -1);

    stacked->addChild(0, new Widget(nullptr));
    stacked->addChild(1, new Widget(nullptr));

    stacked->setSelectedIndex(1);
    EXPECT_EQ(stacked->selectedIndex(), 1);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}