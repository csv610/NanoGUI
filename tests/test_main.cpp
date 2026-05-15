#include <gtest/gtest.h>
#include <nanogui/nanogui.h>
#include <Eigen/Dense>

using namespace nanogui;

TEST(LayoutTest, BoxLayoutBasics) {
    auto layout = new BoxLayout(Orientation::Horizontal, Alignment::Middle, 10, 5);

    EXPECT_EQ(layout->orientation(), Orientation::Horizontal);
    EXPECT_EQ(layout->alignment(), Alignment::Middle);
    EXPECT_EQ(layout->spacing(), 10);
    EXPECT_EQ(layout->margin(), 5);

    delete layout;
}

TEST(LayoutTest, GridLayoutBasics) {
    auto layout = new GridLayout(Orientation::Horizontal, 3, Alignment::Middle, 5, 5);

    EXPECT_EQ(layout->orientation(), Orientation::Horizontal);
    EXPECT_EQ(layout->numColumns(), 3);
    EXPECT_EQ(layout->alignment(), Alignment::Middle);
    EXPECT_EQ(layout->spacing(), 5);

    delete layout;
}

TEST(LayoutTest, GridLayoutRowColCount) {
    auto layout = new GridLayout(Orientation::Horizontal, 2, Alignment::Middle, 5, 5);

    EXPECT_EQ(layout->numRows(), 2);
    EXPECT_EQ(layout->numColumns(), 2);

    layout->setNumRows(4);
    EXPECT_EQ(layout->numRows(), 4);

    delete layout;
}

TEST(WidgetTest, WidgetBasics) {
    Widget widget;

    EXPECT_EQ(widget.position(), Vector2i::Zero());
    EXPECT_EQ(widget.size(), Vector2i::Zero());
    EXPECT_EQ(widget.fixedSize(), Vector2i::Zero());
    EXPECT_EQ(widget.minSize(), Vector2i::Zero());
    EXPECT_EQ(widget.maxSize(), Vector2i::Constant(INT_MAX));

    widget.setPosition(Vector2i(100, 200));
    widget.setSize(Vector2i(300, 400));
    widget.setFixedSize(Vector2i(150, 200));
    widget.setMinSize(Vector2i(50, 50));
    widget.setMaxSize(Vector2i(500, 600));

    EXPECT_EQ(widget.position(), Vector2i(100, 200));
    EXPECT_EQ(widget.size(), Vector2i(300, 400));
    EXPECT_EQ(widget.fixedSize(), Vector2i(150, 200));
    EXPECT_EQ(widget.minSize(), Vector2i(50, 50));
    EXPECT_EQ(widget.maxSize(), Vector2i(500, 600));
}

TEST(WidgetTest, WidgetTheme) {
    Widget widget;
    Theme* defaultTheme = widget.theme();

    EXPECT_NE(defaultTheme, nullptr);

    auto theme = new Theme();
    widget.setTheme(theme);

    EXPECT_EQ(widget.theme(), theme);

    delete theme;
}

TEST(WidgetTest, WidgetVisibility) {
    Widget widget;

    EXPECT_TRUE(widget.visible());
    EXPECT_TRUE(widget.isVisible());

    widget.setVisible(false);
    EXPECT_FALSE(widget.visible());
    EXPECT_FALSE(widget.isVisible());

    widget.setVisible(true);
    EXPECT_TRUE(widget.visible());
}

TEST(WidgetTest, WidgetEnabled) {
    Widget widget;

    EXPECT_TRUE(widget.enabled());
    EXPECT_TRUE(widget.isEnabled());

    widget.setEnabled(false);
    EXPECT_FALSE(widget.enabled());
    EXPECT_FALSE(widget.isEnabled());

    widget.setEnabled(true);
    EXPECT_TRUE(widget.enabled());
}

TEST(ThemeTest, ThemeDefaults) {
    Theme theme;

    EXPECT_EQ(theme.mStandardFontSize, 16);
    EXPECT_EQ(theme.mButtonFontSize, 20);
    EXPECT_EQ(theme.mTextBoxFontSize, 16);

    EXPECT_EQ(theme.mButtonPadding.x(), 20);
    EXPECT_EQ(theme.mButtonPadding.y(), 10);

    EXPECT_GT(theme.mButtonGradientTop.r(), 0);
    EXPECT_GT(theme.mButtonGradientBot.r(), 0);
}

TEST(ThemeTest, ThemeColors) {
    Theme theme;

    EXPECT_EQ(theme.mWindowHeaderHeight, 30);
    EXPECT_EQ(theme.mWindowCloseButtonSize, 18);
    EXPECT_GT(theme.mWindowFill.r(), 0);
    EXPECT_GT(theme.mWindowStroke.r(), 0);
}

TEST(ColorTest, ColorConstructors) {
    Color c1(1.0f, 0.5f, 0.25f, 0.75f);
    EXPECT_FLOAT_EQ(c1.r(), 1.0f);
    EXPECT_FLOAT_EQ(c1.g(), 0.5f);
    EXPECT_FLOAT_EQ(c1.b(), 0.25f);
    EXPECT_FLOAT_EQ(c1.a(), 0.75f);

    Color c2(0.5f);
    EXPECT_FLOAT_EQ(c2.r(), 0.5f);
    EXPECT_FLOAT_EQ(c2.g(), 0.5f);
    EXPECT_FLOAT_EQ(c2.b(), 0.5f);
    EXPECT_FLOAT_EQ(c2.a(), 1.0f);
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

    Color scaled = c1 * 2.0f;
    EXPECT_FLOAT_EQ(scaled.r(), 2.0f);
}

TEST(ColorTest, ColorConversions) {
    Color c(0.5f, 0.5f, 0.5f, 1.0f);

    Vector4f v = c.vector();
    EXPECT_FLOAT_EQ(v.x(), 0.5f);
    EXPECT_FLOAT_EQ(v.y(), 0.5f);
    EXPECT_FLOAT_EQ(v.z(), 0.5f);
    EXPECT_FLOAT_EQ(v.w(), 1.0f);

    Color fromVec(v);
    EXPECT_FLOAT_EQ(fromVec.r(), 0.5f);
    EXPECT_FLOAT_EQ(fromVec.g(), 0.5f);
}

TEST(TextBoxTest, TextBoxBasics) {
    TextBox textbox;

    EXPECT_EQ(textbox.value(), "");
    EXPECT_EQ(textbox.defaultValue(), "");
    EXPECT_EQ(textbox.placeholder(), "");

    textbox.setValue("Hello, World!");
    textbox.setDefaultValue("default");
    textbox.setPlaceholder("Enter text...");

    EXPECT_EQ(textbox.value(), "Hello, World!");
    EXPECT_EQ(textbox.defaultValue(), "default");
    EXPECT_EQ(textbox.placeholder(), "Enter text...");
}

TEST(TextBoxTest, TextBoxCursorPosition) {
    TextBox textbox;
    textbox.setValue("Hello");

    EXPECT_EQ(textbox.cursorPosition(), 5);

    textbox.setCursorPosition(2);
    EXPECT_EQ(textbox.cursorPosition(), 2);
}

TEST(TextBoxTest, TextBoxSelection) {
    TextBox textbox;
    textbox.setValue("Hello");
    textbox.setSelection(1, 3);

    EXPECT_EQ(textbox.selectionStart(), 1);
    EXPECT_EQ(textbox.selectionEnd(), 3);
}

TEST(SliderTest, SliderBasics) {
    Slider slider;

    EXPECT_FLOAT_EQ(slider.value(), 0.0f);
    EXPECT_FLOAT_EQ(slider.minValue(), 0.0f);
    EXPECT_FLOAT_EQ(slider.maxValue(), 1.0f);

    slider.setValue(0.5f);
    slider.setRange(0.0f, 100.0f);

    EXPECT_FLOAT_EQ(slider.value(), 0.5f);
    EXPECT_FLOAT_EQ(slider.minValue(), 0.0f);
    EXPECT_FLOAT_EQ(slider.maxValue(), 100.0f);
}

TEST(ButtonTest, ButtonBasics) {
    Button button;

    EXPECT_FALSE(button.pushed());
    EXPECT_EQ(button.flags(), Button::Normal);

    button.setPushed(true);
    EXPECT_TRUE(button.pushed());

    button.setFlags(Button::Toggle);
    EXPECT_EQ(button.flags(), Button::Toggle);
}

TEST(CheckBoxTest, CheckBoxBasics) {
    CheckBox checkbox;

    EXPECT_FALSE(checkbox.checked());

    checkbox.setChecked(true);
    EXPECT_TRUE(checkbox.checked());

    checkbox.setChecked(false);
    EXPECT_FALSE(checkbox.checked());
}

TEST(ComboBoxTest, ComboBoxBasics) {
    ComboBox combobox;

    EXPECT_EQ(combobox.items().size(), 0);
    EXPECT_EQ(combobox.selectedIndex(), -1);

    combobox.setItems({"Item1", "Item2", "Item3"});
    EXPECT_EQ(combobox.items().size(), 3);
    EXPECT_EQ(combobox.items()[0], "Item1");

    combobox.setSelectedIndex(1);
    EXPECT_EQ(combobox.selectedIndex(), 1);
    EXPECT_EQ(combobox.selectedItem(), "Item2");
}

TEST(SerializerTest, VectorSerialization) {
    Vector2i v2(10, 20);
    Vector3i v3(1, 2, 3);
    Vector4i v4(1, 2, 3, 4);

    std::stringstream ss;

    ss << v2;
    Vector2i v2_out;
    ss >> v2_out;
    EXPECT_EQ(v2, v2_out);

    ss.str("");
    ss << v3;
    Vector3i v3_out;
    ss >> v3_out;
    EXPECT_EQ(v3, v3_out);
}

TEST(SerializerTest, ColorSerialization) {
    Color c(0.25f, 0.5f, 0.75f, 1.0f);

    std::stringstream ss;
    ss << c;

    Color c_out;
    ss >> c_out;

    EXPECT_FLOAT_EQ(c.r(), c_out.r());
    EXPECT_FLOAT_EQ(c.g(), c_out.g());
    EXPECT_FLOAT_EQ(c.b(), c_out.b());
    EXPECT_FLOAT_EQ(c.a(), c_out.a());
}

TEST(LabelTest, LabelBasics) {
    Label label;

    EXPECT_EQ(label.text(), "");
    EXPECT_EQ(label.fontSize(), 16);

    label.setText("Hello, World!");
    label.setFontSize(24);

    EXPECT_EQ(label.text(), "Hello, World!");
    EXPECT_EQ(label.fontSize(), 24);
}

TEST(ProgressBarTest, ProgressBarBasics) {
    ProgressBar progress;

    EXPECT_FLOAT_EQ(progress.value(), 0.0f);

    progress.setValue(0.5f);
    EXPECT_FLOAT_EQ(progress.value(), 0.5f);

    progress.setValue(1.0f);
    EXPECT_FLOAT_EQ(progress.value(), 1.0f);
}

TEST(GraphTest, GraphBasics) {
    Graph graph;

    EXPECT_EQ(graph.values().size(), 0);
    EXPECT_EQ(graph.backgroundColor(), Color(0, 0, 0, 32));

    std::vector<float> values = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
    graph.setValues(values);
    EXPECT_EQ(graph.values().size(), 5);

    graph.setBackgroundColor(Color(255, 0, 0, 128));
    EXPECT_EQ(graph.backgroundColor(), Color(255, 0, 0, 128));
}

TEST(WindowTest, WindowBasics) {
    Window window(nullptr, "Test Window");

    EXPECT_EQ(window.title(), "Test Window");
    EXPECT_FALSE(window.modal());
    EXPECT_TRUE(window.dispose());

    window.setTitle("New Title");
    window.setModal(true);

    EXPECT_EQ(window.title(), "New Title");
    EXPECT_TRUE(window.modal());
}

TEST(StackedWidgetTest, StackedWidgetBasics) {
    StackedWidget stacked;

    EXPECT_EQ(stacked.selectedIndex(), 0);

    stacked.setSelectedIndex(2);
    EXPECT_EQ(stacked.selectedIndex(), 2);

    stacked.addChild(0, new Widget(&stacked));
    stacked.addChild(1, new Widget(&stacked));
    stacked.addChild(2, new Widget(&stacked));

    EXPECT_EQ(stacked.childCount(), 3);
}

TEST(TabWidgetTest, TabWidgetBasics) {
    TabWidget tabwidget;

    EXPECT_EQ(tabwidget.activeTab(), "");

    tabwidget.addTab("Tab1", new Widget(&tabwidget));
    tabwidget.addTab("Tab2", new Widget(&tabwidget));

    EXPECT_EQ(tabwidget.tabCount(), 2);
    EXPECT_TRUE(tabwidget.tabCaption(0) == "Tab1");
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}