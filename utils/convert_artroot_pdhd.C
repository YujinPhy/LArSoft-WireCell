#include <chrono>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "canvas/Utilities/InputTag.h"
#include "gallery/Event.h"

#include "TFile.h"
#include "TH1F.h"
#include "TInterpreter.h"
#include "TROOT.h"

using namespace art;
using namespace std;
using namespace std::chrono;

void convert_artroot_pdhd(std::string const& filename)
{
      //InputTag rawdigits_tag{ "tpcrawdecoder:daq" }; // "raw", before NF
      //InputTag wires_tag{ "wirecell:raw" }; // after NF
      //InputTag AftNoise_tag{ "wclsdatahdfilter:raw" }; // after NF
      InputTag decons_tag{ "wclsdatahd:gauss" }; // after traditional SP
      InputTag dnnroi_tag{ "wclsdatahd:dnnsp" }; // after DNN SP

      //InputTag decons_tag{ "wclsdatanfsp:gauss" };
      //InputTag thres_tag{ "wclsdatanfsp:threshold" };

      // Create a vector of length 1, containing the given filename.
      vector<string> filenames(1, filename);

      // Don't do the following in compiled C++. This code relies on the
      // interactive ROOT system to (implicitly) own the histograms we
      // create on the heap. In a C++ program, this object would be leaked
      // (the memory unrecoverable by the program).


      const int nticks = 6000;
      //const int nchns = 2560; // 1 APA (coldbox)
      const int nchns = 10240; // 4 APA (np04 run)

      //auto h_baseline = new TH1I("h_baseline", "h_baseline", nchns, -0.5, nchns-0.5);
      //auto h_daq = new TH2F("h_daq", "h_daq", nchns, -0.5, nchns-0.5, nticks, 0, nticks);
      //auto h_raw = new TH2F("h_raw", "h_raw", nchns, -0.5, nchns-0.5, nticks, 0, nticks);
  
      //auto hu_raw = new TH2F("hu_raw", "hu_raw", 800, -0.5, 800.5, nticks, 0, nticks);
      //auto hv_raw = new TH2F("hv_raw", "hu_raw", 800, 800.5, 1600.5, nticks, 0, nticks);
      //auto hw_raw = new TH2F("hw_raw", "hw_raw", 960, 1600.5, 2560.5, nticks, 0, nticks);

      //auto hu_denoised = new TH2F("hu_denoised", "hu_denoised", 800, -0.5, 800.5, nticks, 0, nticks);
      //auto hv_denoised = new TH2F("hv_denoised", "hu_denoised", 800, 800.5, 1600.5, nticks, 0, nticks);
      //auto hw_denoised = new TH2F("hw_denoised", "hw_denoised", 960, 1600.5, 2560.5, nticks, 0, nticks);
  

      //TH2F* hu_denoised[4];
      //TH2F* hv_denoised[4];
      //TH2F* hw_denoised[4];
      TH2F* hu_decon[4];
      TH2F* hv_decon[4];
      TH2F* hw_decon[4];
      TH2F* hu_dnnsp[4];
      TH2F* hv_dnnsp[4];
      TH2F* hw_dnnsp[4];

      for (int apa = 0; apa < 4; apa++) 
      {
          int apa_offset = apa * 2560;
  
          //hu_denoised[apa] = new TH2F(Form("hu_denoised%d", apa), Form("hu_denoised APA %d", apa), 800, apa_offset - 0.5, apa_offset + 800.5, nticks, 0, nticks);
          //hv_denoised[apa] = new TH2F(Form("hv_denoised%d", apa), Form("hv_denoised APA %d", apa), 800, apa_offset + 0.5 + 800, apa_offset + 1600.5, nticks, 0, nticks);
          //hw_denoised[apa] = new TH2F(Form("hw_denoised%d", apa), Form("hw_denoised APA %d", apa), 960, apa_offset + 0.5 + 1600, apa_offset + 2560.5, nticks, 0, nticks);

          hu_decon[apa] = new TH2F(Form("hu_decon%d", apa), Form("hu_decon APA %d", apa), 800, apa_offset - 0.5, apa_offset + 800.5, nticks, 0, nticks);
          hv_decon[apa] = new TH2F(Form("hv_decon%d", apa), Form("hv_decon APA %d", apa), 800, apa_offset + 0.5 + 800, apa_offset + 1600.5, nticks, 0, nticks);
          hw_decon[apa] = new TH2F(Form("hw_decon%d", apa), Form("hw_decon APA %d", apa), 960, apa_offset + 0.5 + 1600, apa_offset + 2560.5, nticks, 0, nticks);
  
          hu_dnnsp[apa] = new TH2F(Form("hu_dnnsp%d", apa), Form("hu_dnnsp APA %d", apa), 800, apa_offset, apa_offset + 800, nticks, 0, nticks);
          hv_dnnsp[apa] = new TH2F(Form("hv_dnnsp%d", apa), Form("hv_dnnsp APA %d", apa), 800, apa_offset + 800, apa_offset + 1600, nticks, 0, nticks);
          hw_dnnsp[apa] = new TH2F(Form("hw_dnnsp%d", apa), Form("hw_dnnsp APA %d", apa), 960, apa_offset + 1600, apa_offset + 2560, nticks, 0, nticks);
      }


      int n = 0;
      for (gallery::Event ev(filenames); !ev.atEnd(); ev.next()) 
      {
        // std::cout << "processing event: " << n << std::endl;
        auto aux = ev.eventAuxiliary();
        std::cout << "processing event: " << aux.run() << "-" << aux.event() << std::endl;

        //auto const& rawdigits = *ev.getValidHandle<vector<raw::RawDigit>>(rawdigits_tag);
        //auto const& wires = *ev.getValidHandle<vector<recob::Wire>>(wires_tag);
        //auto const& AftNoise = *ev.getValidHandle<vector<raw::RawDigit>>(AftNoise_tag);
        auto const& deconwires = *ev.getValidHandle<vector<recob::Wire>>(decons_tag);
        auto const& dnndeconwires = *ev.getValidHandle<vector<recob::Wire>>(dnnroi_tag);

        /*
        if (rawdigits.empty()) {
          std::cout << "WARNING: no RawDigit found." << std::endl;
          return;
        }
        */

        //if (AftNoise.empty()) {
        //  std::cout << "WARNING: no recob::Wire found." << std::endl;
        //  return;
        //}

        if (deconwires.empty()) {
          std::cout << "WARNING: no recob::Wire found for decon." << std::endl;
          return;
        }
    
        if (dnndeconwires.empty()) {
          std::cout << "WARNING: no recob::Wire found for dnn decon." << std::endl;
          return;
        }

        // if (thresholds.empty()) {
        //   std::cout << "WARNING: no threshold found for decon." << std::endl;
        //   return;
        // }
        /*
 
       for (auto rd: rawdigits) {
       int channel = rd.Channel();
    
          int nSamples = rd.Samples();

          for (int j = 0; j < nSamples; j++) {

            //h_raw->SetBinContent(channel+1, j+1, signal.at(j));

            if (channel < 800){
              hu_raw->SetBinContent(channel+1, j+1, rd.ADC(j));
            }
            else if (channel < 1600){
              hv_raw->SetBinContent(channel-800 +1, j+1, rd.ADC(j));
            }
            else if (channel < 2560){
              hw_raw->SetBinContent(channel-1600 +1, j+1, rd.ADC(j));
            }

          }

        } // end of rawdigits

        for (auto wire: wires) {

          int channel = wire.Channel();
          int nSamples = wire.NSignal();
          std::vector<float> signal = wire.Signal();

          int apa = channel / 2560;
          int local_channel = channel % 2560;
      
          // std::cout << "channel: " << channel << " NSignal: " << nSamples << std::endl;

          for (int j = 0; j < nSamples; j++) {

            if (local_channel < 800){
              hu_denoised[apa]->SetBinContent(local_channel + 1, j + 1, signal.at(j) * 200.);
            }
            else if (local_channel < 1600){
              hv_denoised[apa]->SetBinContent(local_channel - 800 + 1, j + 1, signal.at(j) * 200.);
            }
            else if (local_channel < 2560){
              hw_denoised[apa]->SetBinContent(local_channel - 1600 + 1, j + 1, signal.at(j) * 200.);
            }

            //h_denoised->SetBinContent(channel+1, j+1, signal.at(j));

            //if (channel < 800){
            //  hu_denoised->SetBinContent(channel+1, j+1, signal.at(j));
            //}
            //else if (channel < 1600){
            //  hv_denoised->SetBinContent(channel-800 +1, j+1, signal.at(j));
            //}
            //else if (channel < 2560){
            //  hw_denoised->SetBinContent(channel-1600 +1, j+1, signal.at(j));
            //}

          }
        } // end of wires
        */
   
        //for (auto rd: AftNoise) {

        //  int channel = rd.Channel();
        //  //int nSamples = nticks; // rd.Samples();
        //  int nSamples = rd.Samples();
        //  int apa = channel / 2560;
        //  int local_channel = channel % 2560;
      
        //  // std::cout << "channel: " << channel << " NSignal: " << nSamples << std::endl;

        //  for (int j = 0; j < nSamples; j++) {

        //    if (local_channel < 800){
        //      hu_denoised[apa]->SetBinContent(local_channel + 1, j + 1, (rd.ADC(j) - rd.GetPedestal()));
        //    }
        //    else if (local_channel < 1600){
        //      hv_denoised[apa]->SetBinContent(local_channel - 800 + 1, j + 1, (rd.ADC(j) - rd.GetPedestal()));
        //    }
        //    else if (local_channel < 2560){
        //      hw_denoised[apa]->SetBinContent(local_channel - 1600 + 1, j + 1, (rd.ADC(j) - rd.GetPedestal()));
        //    }

        //  }
        //} // end of AftNoise digits

        for (auto wire: deconwires) {

            int channel = wire.Channel();
            int nSamples = wire.NSignal();
            std::vector<float> signal = wire.Signal();
    
            int apa = channel / 2560;  // Determine APA index (0 to 3)
            int local_channel = channel % 2560;  // Local channel within APA
    
            for (int j = 0; j < nSamples; j++) {
                if (local_channel < 800) {
                    hu_decon[apa]->SetBinContent(local_channel + 1, j + 1, signal.at(j) * 1000.);
                }
                else if (local_channel < 1600) {
                    hv_decon[apa]->SetBinContent(local_channel - 800 + 1, j + 1, signal.at(j) * 1000.);
                }
                else if (local_channel < 2560) {
                    hw_decon[apa]->SetBinContent(local_channel - 1600 + 1, j + 1, signal.at(j) * 1000.);
                }
            }
        } // end of decon wires
 
        for (auto wire: dnndeconwires) {

            int channel = wire.Channel();
            int nSamples = wire.NSignal();
            std::vector<float> signal = wire.Signal();
    
            int apa = channel / 2560;
            int local_channel = channel % 2560;
    
            for (int j = 0; j < nSamples; j++) {
                if (local_channel < 800) {
                    hu_dnnsp[apa]->SetBinContent(local_channel + 1, j + 1, signal.at(j) * 1000.);
                }
                else if (local_channel < 1600) {
                    hv_dnnsp[apa]->SetBinContent(local_channel - 800 + 1, j + 1, signal.at(j) * 1000.);
                }
                else if (local_channel < 2560) {
                    hw_dnnsp[apa]->SetBinContent(local_channel - 1600 + 1, j + 1, signal.at(j) * 1000.);
                }
            }
        } // end of decon wires

        auto ofile = TFile::Open(Form("magnify-%d-%d.root", aux.run(), aux.event()), "recreate");
    
        for (int apa = 0; apa < 4; apa++) {
            //hu_denoised[apa]->Write();
            //hv_denoised[apa]->Write();
            //hw_denoised[apa]->Write();

            hu_decon[apa]->Write();
            hv_decon[apa]->Write();
            hw_decon[apa]->Write();
        
            hu_dnnsp[apa]->Write();
            hv_dnnsp[apa]->Write();
            hw_dnnsp[apa]->Write();
        }
    
        ofile->Close();

        n++;
        if (n>0) break;
      }


}
