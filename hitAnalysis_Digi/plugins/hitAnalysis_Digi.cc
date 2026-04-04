
// system include files
#include <memory>
#include <iostream>
#include <fstream>
#include <cassert>

using namespace std;


#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/one/EDAnalyzer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/EventSetup.h"

#include "FWCore/Utilities/interface/InputTag.h"
#include "FWCore/Utilities/interface/ESGetToken.h"

#include "FWCore/Framework/interface/MakerMacros.h"

//#include "SimDataFormats/CaloHit/interface/PCaloHitContainer.h"
//#include "DataFormats/CaloRecHit/interface/CaloRecHit.h"
//#include "DataFormats/HGCRecHit/interface/HGCRecHit.h"
//#include "DataFormats/HGCRecHit/interface/HGCRecHitCollections.h"

#include "FWCore/Framework/interface/ESProducer.h"
#include "Geometry/CaloGeometry/interface/CaloGeometry.h"
#include "Geometry/CaloGeometry/interface/CaloSubdetectorGeometry.h"
#include "Geometry/Records/interface/CaloGeometryRecord.h"

#include "DataFormats/HGCDigi/interface/HGCDigiCollections.h"
#include "DataFormats/HGCDigi/interface/HGCDataFrame.h"

#include "Geometry/HGCalGeometry/interface/HGCalGeometry.h"
//#include "Geometry/HGCalGeometry/interface/HGCalGeometryLoader.h"
//#include "Geometry/Records/interface/HGCalGeometryRecord.h"

//#include "Geometry/CaloGeometry/interface/CaloGeometry.h"
//#include "Geometry/Records/interface/CaloGeometryRecord.h"
#include "DataFormats/DetId/interface/DetId.h"



#include "DataFormats/ForwardDetId/interface/HGCalDetId.h"
#include "DataFormats/GeometryVector/interface/GlobalPoint.h"

#include "FWCore/ServiceRegistry/interface/Service.h"
#include "CommonTools/UtilAlgos/interface/TFileService.h"


//ooooooooooOOOOOOOOOOOOOOOOOOOOOOOOOOOOOooooooooooooooooooOOOOOOOOOOOOOOOOOOOOOOOO


#include "SimCalorimetry/HGCalSimAlgos/interface/HGCalSiNoiseMap.h"

#include "DetectorDescription/OfflineDBLoader/interface/GeometryInfoDump.h"
#include "Geometry/Records/interface/IdealGeometryRecord.h"
#include "SimG4CMS/Calo/interface/CaloHitID.h"

#include "DetectorDescription/Core/interface/DDFilter.h"
#include "DetectorDescription/Core/interface/DDFilteredView.h"
#include "DetectorDescription/Core/interface/DDSolid.h"

#include "DataFormats/GeometryVector/interface/Basic3DVector.h"

#include "CLHEP/Units/GlobalSystemOfUnits.h"

#include "FWCore/Utilities/interface/Exception.h"

#include "CLHEP/Geometry/Point3D.h"
#include "CLHEP/Geometry/Plane3D.h"
#include "CLHEP/Geometry/Vector3D.h"

#include "FWCore/ParameterSet/interface/FileInPath.h"




//ooooooooooOOOOOOOOOOOOOOOOOOOOOOOOOOOOOooooooooooooooooooOOOOOOOOOOOOOOOOOOOOOOOO


#include "TH1D.h"
#include "TH2D.h"
#include "TH3D.h"
#include "TTree.h"
//#include "TFile.h"

class hitAnalysis_Digi : public edm::one::EDAnalyzer<edm::one::SharedResources> {

public:
  explicit hitAnalysis_Digi(const edm::ParameterSet&);
  ~hitAnalysis_Digi() override = default;

private:
  void analyze(const edm::Event&, const edm::EventSetup&) override;

  edm::EDGetTokenT<HGCalDigiCollection> digiToken_;
  edm::ESGetToken<CaloGeometry, CaloGeometryRecord> geomToken_;

  // Histograms
  
  // optional tree
  TTree* tree;

  std::vector<float> hit_x;
  std::vector<float> hit_y;
  std::vector<float> hit_z;
  //std::vector<float> detId;
  std::vector<float> layer_;
  std::vector<float> waferU_;
  std::vector<float> waferV_;
  std::vector<float> digiSample;

  int eventNum;

  double adcThrMIP_,adcThrMIPbxm1_;
  //std::map<int,HGCalSiNoiseMap<HGCSiliconDetId> *> noiseMaps_;
  HGCalSiNoiseMap<HGCSiliconDetId> noiseMaps_;
  std::string doseMap_;


};


hitAnalysis_Digi::hitAnalysis_Digi(const edm::ParameterSet& iConfig)
{
      
  digiToken_ = consumes<HGCalDigiCollection>(
    edm::InputTag("simHGCalUnsuppressedDigis", "EE"));
  geomToken_ = esConsumes<CaloGeometry, CaloGeometryRecord>();

  adcThrMIP_ = iConfig.getParameter<double>("adcThrMIP");
  adcThrMIPbxm1_ = iConfig.getParameter<double>("adcThrMIPbxm1");

  doseMap_ = "SimCalorimetry/HGCalSimProducers/data/doseParams_3000fb_fluka-3.7.20.txt" ;


  edm::Service<TFileService> fs;
  //file = new TFile("HGCalDigi.root","RECREATE");
  tree = new TTree("Hits","HGCal_Digi_Info");

  tree->Branch("eventNum",&eventNum);
  //tree->Branch("energy",&hit_energy);
  tree->Branch("x",&hit_x);
  tree->Branch("y",&hit_y);
  tree->Branch("z",&hit_z);
  //tree->Branch("detID",&detId);

  tree->Branch("layer_",&layer_);
  tree->Branch("waferU_",&waferU_);
  tree->Branch("waferV_",&waferV_);
  tree->Branch("digiSample",&digiSample);

    //noiseMaps_ = new HGCalSiNoiseMap<HGCSiliconDetId>;
    noiseMaps_.setDoseMap(iConfig.getParameter<std::string>("doseMap"),
                                   iConfig.getParameter<uint32_t>("scaleByDoseAlgo"));
    noiseMaps_.setFluenceScaleFactor(iConfig.getParameter<double>("scaleByDoseFactor"));
    noiseMaps_.setIleakParam(iConfig.getParameter<edm::ParameterSet>("ileakParam").template getParameter<std::vector<double>>("ileakParam"));
    noiseMaps_.setCceParam(iConfig.getParameter<edm::ParameterSet>("cceParams").template getParameter<std::vector<double>>("cceParamFine"),
                                    iConfig.getParameter<edm::ParameterSet>("cceParams").template getParameter<std::vector<double>>("cceParamThin"),
                                    iConfig.getParameter<edm::ParameterSet>("cceParams").template getParameter<std::vector<double>>("cceParamThick"));



}


//hitDigi_Analyzer::~hitDigi_Analyzer()
//{
//  file->Write();
//  file->Close();
//}


void hitAnalysis_Digi::analyze(const edm::Event& iEvent,
                           const edm::EventSetup& iSetup)
{

 eventNum = iEvent.id().event();

  //hit_energy.clear();
  hit_x.clear();
  hit_y.clear();
  hit_z.clear();
  //detId.clear();

  layer_.clear();
  waferU_.clear();
  waferV_.clear();
  digiSample.clear();
  

  //const CaloGeometry& caloGeom = iSetup.getData(geomToken_);
  edm::ESHandle<CaloGeometry> caloGeom = iSetup.getHandle(geomToken_);
  const HGCalGeometry *hgcalGeom = static_cast<const HGCalGeometry*>(caloGeom->getSubdetectorGeometry(DetId::HGCalEE, ForwardSubdetector::ForwardEmpty));
  
  if(!hgcalGeom) {
    std::cout<<"HGCal geometry not found!"<<std::endl;
    return;
  }

  //static bool geomInitialized=false;
  //if(!geomInitialized){
     noiseMaps_.setGeometry(hgcalGeom, HGCalSiNoiseMap<HGCSiliconDetId>::AUTO, 10);
     //geomInitialized=true;
  //}


  edm::Handle<HGCalDigiCollection> digis;
  iEvent.getByToken(digiToken_, digis);

  std::cout << "==================== EVENT ====================" << std::endl;
  
  const int itSample(2);
  for (const auto& digi : *digis) {

    if(digi.size() <= itSample) continue;
    if(digi.id().det() != DetId::HGCalEE) continue;
    

    HGCSiliconDetId detId(digi.id());

    

    int layer = detId.layer();
    std::pair<int,int> waferUV=detId.waferUV();

    //waferU_ = waferUV.first;
    //waferV_ = waferUV.second;
    auto channel = hgcalGeom->getGeometry(detId);
    if (!channel) continue;

    GlobalPoint position = channel->getPosition();

    hit_x.push_back(position.x());
    hit_y.push_back(position.y());
    hit_z.push_back(position.z());

    layer_.push_back(layer);
    waferU_.push_back(waferUV.first);
    waferV_.push_back(waferUV.second);
    digiSample.push_back(digi.sample(itSample).data());
    
    /*HGCalSiNoiseMap<HGCSiliconDetId>::SiCellOpCharacteristics*/
    //auto siop=noiseMaps_.getSiCellOpCharacteristics(detId);
    //int mipADC=siop.mipADC;
    //cout << mipADC << endl;

    /*uint32_t rawData(digi.sample(itSample).data() );
    bool isTOA( digi.sample(itSample).getToAValid() );
    bool isTDC( digi.sample(itSample).mode() );
    bool isBusy( isTDC && rawData==0 );
    //uint32_t thr( std::floor(mipADC*adcThrMIP_) );
    //bool passThr(isTDC || rawData>thr);
    //BX-1 info
    uint32_t rawDatabxm1(digi.sample(itSample-1).data() );
    bool isTDCbxm1( digi.sample(itSample-1).mode() );*/

   

    //cout << digi.size() << ",  layer:> " << layer_ << ",  waferU:> " << waferU_ << ",   waferV:>  " << waferV_ << endl;
//
    //cout << rawData << ",   " << rawDatabxm1 << ",   " << isTOA << ",    " << isTDC << ",   " << isBusy /*<< ",    " << thr*/ << endl;

    
  }
  tree->Fill();
  
  
}

//define this as a plug-in
DEFINE_FWK_MODULE(hitAnalysis_Digi);
