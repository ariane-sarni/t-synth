// USING
/*
 1. PortAudio for sound out of speakers
 2. RTMidi for piano 
 3. FFTW For acoustic
 4. JUCE For reaper
*/


#include <iostream>
#include <portaudio.h>


/*
Programming with PortAudio

Below are the steps to writing a PortAudio application using the callback technique:

    Write a callback function that will be called by PortAudio when audio processing is needed.
    Initialize the PA library and open a stream for audio I/O.
    Start the stream. Your callback function will be now be called repeatedly by PA in the background.
    In your callback you can read audio data from the inputBuffer and/or write data to the outputBuffer.
    Stop the stream by returning 1 from your callback, or by calling a stop function.
    Close the stream and terminate the library.

    */

struct paTestData
{
    float left_phase;
    float right_phase;
};

static int patestcallback(const void *inputBuffer, void *outputBuffer, unsigned long framesPerBuffer,
                        const PaStreamCallbackTimeInfo* timeInfo, PaStreamCallbackFlags statusFlags, void *userData)
                        {
                            paTestData *data = (paTestData*)userData;
                            float *out = (float*)outputBuffer;
                            unsigned int i;
                            (void) inputBuffer;
                            for (i = 0; i < framesPerBuffer; i++) 
                            {
                                *out++ = data->left_phase;
                                *out++ = data->right_phase;
                                data->left_phase += 0.01f;
                                if (data->left_phase >= 1.0f) 
                                {
                                    data->left_phase -= 2.0f;

                                }
                                if (data->right_phase >= 1.0f)
                                {
                                    data->right_phase -= 2.0f;
                                }
                            }
                            return 0;
                        }


void check_error(PaError &err)
{
    if (err != paNoError)
    {
        std::cout << "Error with initialization." << std::endl;
    }
}


int main()
{
    PaError err;
    err = Pa_Initialize();
    check_error(err);

    int numDevices = Pa_GetDeviceCount();

    std::cout << "Devices = " << numDevices << std::endl;

    const PaDeviceInfo* deviceInfo;

    for (int i = 0; i < numDevices; i++) {
        deviceInfo = Pa_GetDeviceInfo(i);
        std::cout << std::endl << "Name = " << deviceInfo->name;

    }

    int defaultDevice = 0;
    

    err = Pa_Terminate();
    check_error(err);
    return 0;

}