
// system include files
#include <memory>
#include <iostream>

#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/one/EDAnalyzer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/EventSetup.h"

#include "FWCore/Utilities/interface/InputTag.h"
#include "FWCore/Utilities/interface/ESGetToken.h"

#include "FWCore/Framework/interface/MakerMacros.h"

//#include "SimDataFormats/CaloHit/interface/PCaloHitContainer.h"
//#include "DataFormats/CaloRecHit/interface/CaloRecHit.h"
#include "DataFormats/HGCRecHit/interface/HGCRecHit.h"
#include "DataFormats/HGCRecHit/interface/HGCRecHitCollections.h"

#include "FWCore/Framework/interface/ESProducer.h"
#include "Geometry/CaloGeometry/interface/CaloGeometry.h"
#include "Geometry/CaloGeometry/interface/CaloSubdetectorGeometry.h"
#include "Geometry/Records/interface/CaloGeometryRecord.h"
#include "DataFormats/DetId/interface/DetId.h"

#include "DataFormats/ForwardDetId/interface/HGCalDetId.h"
#include "DataFormats/GeometryVector/interface/GlobalPoint.h"

#include "FWCore/ServiceRegistry/interface/Service.h"
#include "CommonTools/UtilAlgos/interface/TFileService.h"

#include "TH1D.h"
#include "TH2D.h"
#include "TH3D.h"
#include "TTree.h"


class hitAnalysis_Reco : public edm::one::EDAnalyzer<edm::one::SharedResources> {

public:
  explicit hitAnalysis_Reco(const edm::ParameterSet&);
  ~hitAnalysis_Reco() override = default;

private:
  void analyze(const edm::Event&, const edm::EventSetup&) override;

  //edm::EDGetTokenT<edm::PCaloHitContainer> hitToken_;
  edm::EDGetTokenT<HGCRecHitCollection> hitToken_;
  edm::ESGetToken<CaloGeometry, CaloGeometryRecord> geomToken_;

  // Histograms
  TH1D* h_energy;
  //TH1D* h_time;

  TH1D* h_x;
  TH1D* h_y;
  TH1D* h_z;

  TH2D* h_xy;
  TH2D* h_xz;
  TH2D* h_yz;

  TH3D* h_xyz;

  // optional tree
  TTree* tree;

  std::vector<float> hit_energy;
  std::vector<float> hit_x;
  std::vector<float> hit_y;
  std::vector<float> hit_z;
  std::vector<float> detId;

  int eventNum;

};


hitAnalysis_Reco::hitAnalysis_Reco(const edm::ParameterSet& iConfig)
{
  //hitToken_ = consumes<edm::PCaloHitContainer>(
  //    edm::InputTag("g4SimHits","HGCHitsEE"));
  hitToken_ = consumes<HGCRecHitCollection>(
      edm::InputTag("HGCalRecHit","HGCEERecHits"));
      
  geomToken_ = esConsumes<CaloGeometry, CaloGeometryRecord>();

  edm::Service<TFileService> fs;

  h_energy = fs->make<TH1D>("energy","Hit Energy",100,0,0.01);

  h_x = fs->make<TH1D>("x","Hit X",100, -100, 100);
  h_y = fs->make<TH1D>("y","Hit Y",100, 0, 200);
  h_z = fs->make<TH1D>("z","Hit Z",500, -400, 0);

  h_xy = fs->make<TH2D>("xy","XY hit map",200,-300,300,200,-300,300);
  h_xz = fs->make<TH2D>("xz","XZ hit map",400, -200, 200, 400, -400, 0);
  h_yz = fs->make<TH2D>("yz","YZ hit map",400, -100, 200, 400, -400, 0);

  h_xyz = fs->make<TH3D>("xyz","3D hit map",
                         100, -100, 100,
                         100, 0, 200,
                         500, -400, 0);

  tree = fs->make<TTree>("Hits","MCT Hits");

  tree->Branch("eventNum",&eventNum);
  tree->Branch("energy",&hit_energy);
  tree->Branch("x",&hit_x);
  tree->Branch("y",&hit_y);
  tree->Branch("z",&hit_z);
  tree->Branch("detID",&detId);
  


}


void hitAnalysis_Reco::analyze(const edm::Event& iEvent,
                           const edm::EventSetup& iSetup)
{

  hit_energy.clear();
  hit_x.clear();
  hit_y.clear();
  hit_z.clear();
  detId.clear();
  
  eventNum = iEvent.id().event();

  const CaloGeometry& caloGeom = iSetup.getData(geomToken_);

  edm::Handle<HGCRecHitCollection> hits;
  iEvent.getByToken(hitToken_, hits);

  std::cout << "==================== EVENT ====================" << std::endl;

  for (const auto& hit : *hits) {

    DetId id(hit.id());

    auto hgcalGeom = caloGeom.getSubdetectorGeometry(id);
    if (!hgcalGeom) continue;
    
    auto hitPos = hgcalGeom->getGeometry(id);
    if (!hitPos) continue;

    GlobalPoint position = hitPos->getPosition();

    double x = position.x();
    double y = position.y();
    double z = position.z();
    double detID = id.rawId();
    
    double energy = hit.energy();

    // fill histograms
    h_energy->Fill(energy);
    

    h_x->Fill(x);
    h_y->Fill(y);
    h_z->Fill(z);

    h_xy->Fill(x,y);
    h_xz->Fill(x,z);
    h_yz->Fill(y,z);

    h_xyz->Fill(x,y,z);

    // tree variables
    hit_energy.push_back(energy);
    hit_x.push_back(x);
    hit_y.push_back(y);
    hit_z.push_back(z);
    detId.push_back(detID);

    
  }
  tree->Fill();
  
}


DEFINE_FWK_MODULE(hitAnalysis_Reco);
