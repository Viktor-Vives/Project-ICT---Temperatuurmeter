using System;
using System.Globalization;
using System.IO.Ports;
using System.Threading.Tasks;
using System.Windows;

namespace Temp_Reader_V1._01
{
    public partial class MainWindow : Window
    {
        SerialPort mijnPoort = new SerialPort();

        public MainWindow()
        {
            InitializeComponent();

            mijnPoort.BaudRate = 9600;
            mijnPoort.StopBits = StopBits.One;
            mijnPoort.DataBits = 8;
            mijnPoort.Parity = Parity.None;

            // BELANGRIJK: zonder DTR stuurt de Arduino (UNO R4) geen data
            mijnPoort.DtrEnable = true;
            mijnPoort.RtsEnable = true;

            // Arduino's println eindigt op "\r\n"
            mijnPoort.NewLine = "\r\n";

            // Max. 2 s wachten op een regel (Arduino stuurt elke 1 s)
            mijnPoort.ReadTimeout = 2000;
        }

        private void Verbinden_Click(object sender, RoutedEventArgs e)
        {
            mijnPoort.PortName = "COM5";
                mijnPoort.Open();
                MessageBox.Show("Verbinding met Arduino gemaakt!");
            
        }

        private bool isAanHetLezen = false;
        float maxtemp = 0;

        private async void TemperatuurLezen_Click(object sender, RoutedEventArgs e)
        {
            if (!mijnPoort.IsOpen)
            {
                MessageBox.Show("Maak eerst verbinding met de Arduino.");
                return;
            }

            if (isAanHetLezen) return;      // niet 2x de lus starten
            isAanHetLezen = true;

            mijnPoort.DiscardInBuffer();    // oude metingen weggooien

            while (mijnPoort.IsOpen)
            {
                
                    // ReadLine op de achtergrond, zodat het venster niet bevriest
                    string data = await Task.Run(() => mijnPoort.ReadLine());

                    lblTemperatuur.Content = data.Trim() + " °C";

                    float temperatuur = float.Parse(data, CultureInfo.InvariantCulture); //arduino stuurt met punt als decimaalteken dus hier willen daar vanaf


                    if (temperatuur > maxtemp)
                    {
                        maxtemp = temperatuur;
                        lblmax.Content = maxtemp.ToString("F1") + " °C";
                    }

            }

           
        }

        private void VerbindingSluiten_Click(object sender, RoutedEventArgs e)
        {
            if (mijnPoort.IsOpen)
            {
                mijnPoort.Close();
                MessageBox.Show("Verbinding gesloten.");
            }
        }
    }
}