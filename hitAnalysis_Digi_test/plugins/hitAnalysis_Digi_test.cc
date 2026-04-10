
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
#include <unordered_map>

class hitAnalysis_Digi_test : public edm::one::EDAnalyzer<edm::one::SharedResources> {

public:
  explicit hitAnalysis_Digi_test(const edm::ParameterSet&);
  ~hitAnalysis_Digi_test() override = default;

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
  std::vector<float> cellU_;
  std::vector<float> cellV_;

  std::vector<float> waferX_;
  std::vector<float> waferY_;
  std::vector<float> cellX_;
  std::vector<float> cellY_;

  std::vector<float> digiSample0;
  std::vector<float> digiSample1;
  std::vector<float> digiSample2;
  std::vector<float> digiSample3;
  std::vector<float> digiSample4;
  std::vector<float> digiSampleFull;
  std::vector<float> sample;
  //std::vector<float> digiEnergy;


  int eventNum;

  double adcThrMIP_,adcThrMIPbxm1_;
  //std::map<int,HGCalSiNoiseMap<HGCSiliconDetId> *> noiseMaps_;
  HGCalSiNoiseMap<HGCSiliconDetId> noiseMaps_;
  std::string doseMap_;

  std::unordered_map<int, TH2F*> waferOccupancy_;


};


hitAnalysis_Digi_test::hitAnalysis_Digi_test(const edm::ParameterSet& iConfig)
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
  tree->Branch("cellU_",&cellU_);
  tree->Branch("cellV_",&cellV_);
  tree->Branch("waferX_", &waferX_);
  tree->Branch("waferY_", &waferY_);
  tree->Branch("cellX_", &cellX_);
  tree->Branch("cellY_", &cellY_);
  tree->Branch("digiSample0",&digiSample0);
  tree->Branch("digiSample1",&digiSample1);
  tree->Branch("digiSample2",&digiSample2);
  tree->Branch("digiSample3",&digiSample3);
  tree->Branch("digiSample4",&digiSample4);
  tree->Branch("digiSampleFull",&digiSampleFull);
  tree->Branch("sample", &sample);
  //tree->Branch("digiEnergy", &digiEnergy);
  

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


void hitAnalysis_Digi_test::analyze(const edm::Event& iEvent,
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
  cellU_.clear();
  cellV_.clear();

  waferX_.clear();
  waferY_.clear();
  cellX_.clear();
  cellY_.clear();

  digiSample0.clear();
  digiSample1.clear();
  digiSample2.clear();
  digiSample3.clear();
  digiSample4.clear();
  digiSampleFull.clear();
  sample.clear();
  //digiEnergy.clear();
  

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
  
  const int itSample0(0);
  const int itSample1(1);
  const int itSample2(2);
  const int itSample3(3);
  const int itSample4(4);
  for (const auto& digi : *digis) {

    if(digi.size() <= itSample0) continue;
    if(digi.id().det() != DetId::HGCalEE) continue;
    

    HGCSiliconDetId detId(digi.id());

    

    int layer = detId.layer();
    std::pair<int,int> waferUV=detId.waferUV();
    std::pair<int,int> cellUV=detId.cellUV();
    std::pair<int,int> waferXY=detId.waferXY();
    std::pair<int,int> cellXY=detId.cellXY();

    //cout << detId.isEE() << ",   layer:>" << layer << ",   U,V:>  " << detId.waferUV().first << ",  " << detId.waferUV().second << ",   X,Y:>  " << detId.waferXY().first << ",  " << detId.waferXY().second << endl;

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
    cellU_.push_back(cellUV.first);
    cellV_.push_back(cellUV.second);
    waferX_.push_back(waferXY.first);
    waferY_.push_back(waferXY.second);
    cellX_.push_back(cellXY.first);
    cellY_.push_back(cellXY.second);

    int key = layer*10000 + waferUV.first*100 + waferUV.second;
    //std::cout << detId.cellUV().first << "   " << detId.cellUV().second << std::endl;

    if(waferOccupancy_.find(key) == waferOccupancy_.end()){
      edm::Service<TFileService> fs;

      char name[5000];
      sprintf(name, "wafer_occ_L%d_X%d_Y%d", layer, waferXY.first, waferXY.second);

      waferOccupancy_[key] = fs->make<TH2F>(name, name, 80, -40, 40, 50, -25, 25);

    }

    waferOccupancy_[key]->Fill(cellXY.first, cellXY.second);

    digiSample0.push_back(digi.sample(itSample0).data());
    digiSample1.push_back(digi.sample(itSample1).data());
    digiSample2.push_back(digi.sample(itSample2).data());
    digiSample3.push_back(digi.sample(itSample3).data());
    digiSample4.push_back(digi.sample(itSample4).data());
    sample.push_back(digi.size());
    for (int i=0;i<digi.size();i++)
    {
      const HGCSample& s = digi.sample(i);
      digiSampleFull.push_back(s.data());
      //std::cout << i << ",   " << s.data() << std::endl;
    } 

    //This part is not working Yet

    //double gain, noise, mipCharge;
    //std::vector<double> chargeToADC;
    //int thickness, type;
    //int mipADC;
    //HGCalSiNoiseMap<HGCSiliconDetId>::GainRange_t gainRange;
    //int cellType;
    //auto siop=noiseMaps_.getSiCellOpCharacteristics(detId);
    //double cellCap, cellVol, mipEqfC, radius;
    //std::vector<double> cceParam;
    //int subdet, Layer, aimMIPtoADC;

    /*noiseMaps_.getSiCellOpCharacteristics(
        cellCap,
        cellVol,
        mipEqfC,
        cceParam,
        subdet,
        Layer,
        radius,
        gainRange,
        aimMIPtoADC//gain,
        //noise,
        //mipCharge,
        //chargeToADC,
        //thickness,
        //type,
        //mipADC,
        //gainRange,
        //cellType
    );*/
    //mipADC = siop.mipADC;
    //float adc = digi.sample(itSample2).data();
    //float mip = float(adc)/float(mipADC);

    //double mipToGeV = 0.00035;
    //double energy = mip * mipToGeV;

    //digiEnergy.push_back(energy);



    //std::cout << "DetId: " << detId.rawId()
    //      << " subdet: " << detId.subdetId()
    //      //<< " NoiseMap pointer: " << noiseMaps_ 
    //      << std::endl;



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
DEFINE_FWK_MODULE(hitAnalysis_Digi_test);
