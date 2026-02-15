#include <gtk/gtk.h>

static void button1_callback (GtkWidget *widget, gpointer   data)   // calback function for button 1 click event
{
  g_print ("Button 1 clicked!\n");
}

static void button2_callback (GtkWidget *widget, gpointer   data)  // callback function for button 2 click event
{
  g_print ("Button 2 clicked!\n");
}

static void quite_callback (GtkWidget *widget, gpointer   data)   // callback function for quit button click event
{
  g_print ("app closing \n");
}

// activate function called when the application is launched, responsible for creating the GUI
static void activate (GtkApplication *app,gpointer        user_data)   
{
  GtkWidget *window;  // crete a new window pointer to hold the window widget
  GtkWidget *grid;  // create a new grid pointer to hold the grid widget
  GtkWidget *button;  // create a new button pointer to hold the button widget

  window = gtk_application_window_new (app);    // create a new window for the application
  gtk_window_set_title (GTK_WINDOW (window), "USER GUI");  // set the title of the window to "Window"
  gtk_window_set_default_size (GTK_WINDOW (window), 200, 200);  // set the default size of the window to 200x200 pixels

  /* Here we construct the container that is going pack our buttons */
  grid = gtk_grid_new ();  // create a new grid container to hold the buttons
  gtk_grid_set_row_spacing (GTK_GRID (grid), 5);  // set the spacing between rows in the grid to 5 pixels
  gtk_grid_set_column_spacing (GTK_GRID (grid), 5);  // set the spacing between columns in the grid to 5 pixels 

  /* Pack the container in the window */
  gtk_container_add (GTK_CONTAINER (window), grid);

  button = gtk_button_new_with_label ("Button 1");
  g_signal_connect (button, "clicked", G_CALLBACK (button1_callback), NULL);

  /* Place the first button in the grid cell (0, 0), and make it fill
   * just 1 cell horizontally and vertically (ie no spanning)
   */
  gtk_grid_attach (GTK_GRID (grid), button, 0, 0, 1, 1);

  button = gtk_button_new_with_label ("Button 2");
  g_signal_connect (button, "clicked", G_CALLBACK (button2_callback), NULL);

  /* Place the second button in the grid cell (1, 0), and make it fill
   * just 1 cell horizontally and vertically (ie no spanning)
   */
  gtk_grid_attach (GTK_GRID (grid), button, 1, 0, 1, 1);

  button = gtk_button_new_with_label ("Quit");
  g_signal_connect_swapped (button, "clicked", G_CALLBACK (quite_callback), window);
  g_signal_connect_swapped (button, "clicked", G_CALLBACK (gtk_window_close), window);


  /* Place the Quit button in the grid cell (0, 1), and make it
   * span 2 columns.
   */
  gtk_grid_attach (GTK_GRID (grid), button, 0, 1, 2, 1);

  /* Now that we are done packing our widgets, we show them all
   * in one go, by calling gtk_widget_show_all() on the window.
   * This call recursively calls gtk_widget_show() on all widgets
   * that are contained in the window, directly or indirectly.
   */
  gtk_widget_show_all (window);   // function to show all widgets in the window, making them visible to the user

}

int main (int    argc,char **argv)
{
  GtkApplication *app;  // create a new GtkApplication pointer to hold the application instance
  int status;  // create an integer variable to hold the status of the application

  app = gtk_application_new ("org.gtk.example", G_APPLICATION_FLAGS_NONE);  // create a new GtkApplication instance with the specified application ID and flags
  g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);  // connect the "activate" signal of the application to the activate function, which will be called when the application is launched
  status = g_application_run (G_APPLICATION (app), argc, argv);  // run the application, passing in the command-line arguments, and store the status of the application in the status variable
  g_object_unref (app);  // unreference the application object, freeing any resources associated with it

  return status;  // return the status of the application to the operating system, indicating whether it exited successfully or with an error
}
