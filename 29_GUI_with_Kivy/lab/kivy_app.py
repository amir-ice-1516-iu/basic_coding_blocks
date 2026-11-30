"""Optional Kivy UI. The application logic remains independent of the toolkit."""

from block import ViewState, present_temperature


def main() -> None:
    # Delay imports so headless users can compile and test without Kivy.
    from kivy.app import App
    from kivy.uix.boxlayout import BoxLayout
    from kivy.uix.button import Button
    from kivy.uix.label import Label
    from kivy.uix.textinput import TextInput

    class TemperatureApp(App):
        def build(self):
            self.title = "Temperature status"
            state = ViewState(False, "No data")
            panel = BoxLayout(orientation="vertical", padding=16, spacing=8)
            entry = TextInput(hint_text="Temperature in Celsius", multiline=False)
            status = Label(text=state.status)
            error = Label(text="")
            button = Button(text="Add simulated sample")

            def submit(_widget):
                nonlocal state
                state = present_temperature(entry.text, state)
                status.text = state.status
                error.text = state.error

            button.bind(on_release=submit)
            entry.bind(on_text_validate=submit)
            for widget in (entry, button, status, error):
                panel.add_widget(widget)
            return panel

    TemperatureApp().run()


if __name__ == "__main__":
    main()
