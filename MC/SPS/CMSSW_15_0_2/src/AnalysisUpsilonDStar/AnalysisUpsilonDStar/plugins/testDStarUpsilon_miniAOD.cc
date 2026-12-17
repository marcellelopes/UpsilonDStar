
// system include files
#include <memory>
#include <iomanip>
#include <iostream>
#include <string>
#include <set>
#include <utility>
#include <algorithm> // std::sort, std::swap
#include <math.h>
#include <unordered_set>
#include <utility>

// ROOT
#include <TLorentzVector.h>
#include <TVector3.h>
#include <TH1.h>
#include <TProfile.h>
#include <TTree.h>
#include <TMath.h>

// CMS Framework (FWCore)
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/one/EDAnalyzer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"
#include "FWCore/MessageLogger/interface/MessageLogger.h"
#include "FWCore/ServiceRegistry/interface/Service.h"
#include "FWCore/Utilities/interface/InputTag.h"
#include "CommonTools/UtilAlgos/interface/TFileService.h"

// DataFormats
#include "DataFormats/HepMCCandidate/interface/GenParticle.h"
#include "DataFormats/HepMCCandidate/interface/GenParticleFwd.h"
#include "DataFormats/PatCandidates/interface/PackedGenParticle.h"
#include "DataFormats/PatCandidates/interface/PackedCandidate.h"
#include "DataFormats/PatCandidates/interface/Muon.h"
#include "DataFormats/PatCandidates/interface/Electron.h"
#include "DataFormats/PatCandidates/interface/PATObject.h"
#include "DataFormats/Math/interface/deltaR.h"
#include "DataFormats/Common/interface/TriggerResults.h"
#include "DataFormats/HLTReco/interface/TriggerObject.h"
#include "DataFormats/PatCandidates/interface/TriggerObjectStandAlone.h"
#include "DataFormats/L1Trigger/interface/BXVector.h"
#include "DataFormats/L1Trigger/interface/Muon.h"
#include "DataFormats/PatCandidates/interface/TriggerEvent.h"
#include "DataFormats/GsfTrackReco/interface/GsfTrack.h"
#include "DataFormats/GsfTrackReco/interface/GsfTrackFwd.h"
#include "DataFormats/MuonReco/interface/MuonSelectors.h"
#include "DataFormats/MuonReco/interface/MuonQuality.h"
#include "DataFormats/VertexReco/interface/Vertex.h"

// Vertexing
#include "FWCore/Framework/interface/ESHandle.h"
#include "DataFormats/Common/interface/Handle.h"
#include "TrackingTools/TransientTrack/interface/TransientTrack.h"
#include "TrackingTools/TransientTrack/interface/TransientTrackBuilder.h"
#include "TrackingTools/Records/interface/TransientTrackRecord.h"
#include "RecoVertex/VertexPrimitives/interface/TransientVertex.h"
#include "TrackingTools/IPTools/interface/IPTools.h"
#include "RecoVertex/VertexTools/interface/VertexDistance3D.h"
#include "RecoVertex/VertexTools/interface/VertexDistanceXY.h"
#include "RecoVertex/PrimaryVertexProducer/interface/VertexHigherPtSquared.h"
#include "RecoVertex/KalmanVertexFit/interface/KalmanVertexFitter.h"

// Other
#include "FWCore/Common/interface/TriggerNames.h"
#include "PhysicsTools/PatUtils/interface/TriggerHelper.h"
#include "EgammaAnalysis/ElectronTools/interface/ElectronEffectiveArea.h"
#include "SimDataFormats/PileupSummaryInfo/interface/PileupSummaryInfo.h" //for pileup
#include "DataFormats/MuonReco/interface/Muon.h"
#include "DataFormats/MuonReco/interface/MuonFwd.h"
#include "RecoBTag/SoftLepton/interface/MuonTagger.h"
#include "RecoBTag/SoftLepton/interface/MuonTaggerNoIP.h"
#include "RecoBTag/SoftLepton/interface/MuonTaggerNoIPMLP.h"

using namespace pat;
using namespace std;
using namespace edm;
using namespace reco;

class testDStarUpsilon_miniAOD : public edm::one::EDAnalyzer<edm::one::SharedResources>
{
public:
    explicit testDStarUpsilon_miniAOD(const edm::ParameterSet &);
    ~testDStarUpsilon_miniAOD() override;

    static void fillDescriptions(edm::ConfigurationDescriptions &descriptions);

private:
    void beginJob() override;
    void analyze(const edm::Event &, const edm::EventSetup &) override;
    void endJob() override;

    std::map<std::string, TProfile *> tprofile_;

    // Token for miniAOD

    void beginRun(edm::Run const &, edm::EventSetup const &);
    void endRun(edm::Run const &, edm::EventSetup const &);
    void beginLuminosityBlock(edm::LuminosityBlock const &, edm::EventSetup const &);
    void endLuminosityBlock(edm::LuminosityBlock const &, edm::EventSetup const &);

    int i;
    int run_number, lumi, event_number;

    edm::EDGetToken tracks_;
    edm::EDGetToken hVtx_;
    edm::EDGetToken beamSpotHandle_;
    edm::EDGetToken trigger;

    edm::EDGetTokenT<pat::MuonCollection> muonCollToken;
    //edm::EDGetTokenT<reco::MuonCollection> muonCollToken;
    edm::EDGetTokenT<pat::PackedGenParticleCollection> genCollToken;
    edm::EDGetTokenT<reco::GenParticleCollection> genToken_;
    edm::EDGetTokenT<BXVector<l1t::Muon>> l1MuonCollToken;
    edm::EDGetTokenT<edm::TriggerResults> trigResultsToken;
    edm::ESGetToken<TransientTrackBuilder, TransientTrackRecord> transientTrackToken_;

    struct pair_hash
    {
        template <class T1, class T2>
        std::size_t operator()(const std::pair<T1, T2> &p) const
        {
            auto h1 = std::hash<T1>{}(p.first);
            auto h2 = std::hash<T2>{}(p.second);
            return h1 ^ h2;
        }
    };

    TTree *Tree;
    TTree *Tree4;
    TTree *TreeGen;
    //TTree *TreeTeste;
    //TTree *TreeTeste2;
    //TTree *TreeTeste3;

    TTree *treemc;

    // Variables from D* and other analysis variables

    double Pis_pt, Pis_eta, Pis_phi;
    double Pi_pt, Pi_eta, Pi_phi;
    double K_pt, K_eta, K_phi;
    double DS_pt, DS_eta, DS_phi, DS_mass_reco, DS_rapidity;
    double D0_pt, D0_eta, D0_phi, D0_mass_reco, D0_rapidity;
    double CL_vertex, sum_ptVertex2, sum_ptVertex, Delta_mass;
    double x_p, y_p, z_p;
    double x_s, y_s, z_s;
    double L_abs, L_sigma;
    double cos_phi, pt_tracks;
    int Kiter, Piiter, Pisiter;
    double trackSlow_pt, trackSlow_eta, trackSlow_phi, trackSlow_charge;
    double track1_pt, track1_eta, track1_phi, track1_charge;
    double track2_pt, track2_eta, track2_phi, track2_charge;
    double track3_pt, track3_eta, track3_phi, track3_charge;
    double track4_pt, track4_eta, track4_phi, track4_charge;

    // from J/psi
    TH1F *h_RecDiMuonM;
    TH1F *h_RecDiMuonM2;
    TH1F *h_GenDiMuonM;
    TH1F *h_MassRes;
    TH1F *h_MupTRes;

    TLorentzVector UpsilonP4;

    TLorentzVector Upsilon2P4;

    //reco::Track tr1;
    //reco::Track tr2;

    pat::PackedCandidate tr1;
    pat::PackedCandidate tr2;

    int vertex_size, num_tracks;
    bool passTrigger;
    double mu1_pt, mu1_eta, mu1_phi, mu1_mass;
    double amu1_pt, amu1_eta, amu1_phi, amu1_mass;
    double mu2_pt, mu2_eta, mu2_phi, mu2_mass;
    double amu2_pt, amu2_eta, amu2_phi, amu2_mass;
    double UpsilonReco1_pt, UpsilonReco1_eta, UpsilonReco1_phi, UpsilonReco1_mass, UpsilonReco1_rapidity;

    ///////////////////////
    /////// GEN ///////////
    ///////////////////////

    int NupsilonGen, NMuonGen, NaMuonGen, NdstarGen, NdzeroGen, NpislowGen, upsilon_gen_status, dstar_gen_status, dstar_gen_mother_pdgId, upsilon_gen_daughter_pdgId_1, upsilon_gen_daughter_pdgId_2, upsilon_gen_mother_pdgId;

    double upsilon_gen_pt, upsilon_gen_phi, upsilon_gen_eta, upsilon_gen_mass, upsilon_gen_vtxZ, upsilon_gen_rapidity;

    double muon_gen_pt, muon_gen_phi, muon_gen_eta, muon_gen_vtxZ;

    int muon_gen_ch;

    double amuon_gen_pt, amuon_gen_phi, amuon_gen_eta, amuon_gen_vtxZ;

    int amuon_gen_ch;

    double dstar_gen_pt, dstar_gen_phi, dstar_gen_eta, dstar_gen_mass, dstar_gen_vtxZ, dstar_gen_rapidity;

    int dstar_gen_ch;

    double dzero_gen_pt, dzero_gen_phi, dzero_gen_eta, dzero_gen_mass, dzero_gen_ch, dzero_gen_vtxZ, dzero_gen_rapidity;

    double pislow_gen_pt, pislow_gen_phi, pislow_gen_eta, pislow_gen_mass, pislow_gen_vtxZ;

    int pislow_gen_ch;

    int numberValidHitsTrack1, numberValidHitsTrack2, numberValidHitsTrack3;

    ///////////////////////
    /////// END GEN ///////
    ///////////////////////

    //int nvtx, ntrk, trk_n_hits, trk_n_valid_hits, trk_charge;
    //double vtx_z, trk_pt, trk_eta, trk_phi, trk_dxy, trk_dz, trk_chi2_ndof;

    double ctau;
    bool is_Upsilonprompt = false;

    double PV_x = 0;
    double PV_y = 0;

    double PV2_x = 0;
    double PV2_y = 0;

    double r_xy = 0;
    double L_xy = 0;

    double x_diff = 0;
    double y_diff = 0;

    double r_xy2 = 0;
    double L_xy2 = 0;

    double x_diff2 = 0;
    double y_diff2 = 0;

    double x_diff3 = 0;
    double y_diff3 = 0;

    double r_xy3 = 0;

    double CL = 0;
    double CL2 = 0;

    double Ctau_ok = 0;
    double Ctau2_ok = 0;

    double Upsilon1_x = 0;
    double Upsilon1_y = 0;

    double Upsilon2_x = 0;
    double Upsilon2_y = 0;

    double fourmuons_x = 0;
    double fourmuons_y = 0;

    double UpsilonReco1_px = 0;
    double UpsilonReco1_py = 0;
    double UpsilonReco2_px = 0;
    double UpsilonReco2_py = 0;
    double scalar_prod1 = 0;
    double scalar_prod2 = 0;
    // double CL_vertex = 0;

    int sv = 0;
    std::vector<double> lepton1_fromPV, lepton2_fromPV, lepton3_fromPV, lepton4_fromPV;
    std::vector<double> lepton1_pvassq, lepton2_pvassq, lepton3_pvassq, lepton4_pvassq;

    double lepton1frompv = -10;
    double lepton2frompv = -10;
    double lepton3frompv = -10;
    double lepton4frompv = -10;
    double lepton1pvassq = -10;
    double lepton2pvassq = -10;
    double lepton3pvassq = -10;
    double lepton4pvassq = -10;
    int lepton1PVIndex = -1;
    int lepton2PVIndex = -1;
    int lepton3PVIndex = -1;
    std::vector<std::string> triggerlist;
};

//
// constructors and destructor
//
testDStarUpsilon_miniAOD::testDStarUpsilon_miniAOD(const edm::ParameterSet &iConfig)
{

    edm::Service<TFileService> fs;

    // from J/psi

    Tree = fs->make<TTree>("tree", "tree");

    Tree->Branch("event_number", &event_number, "event_number/I");
    Tree->Branch("run_number", &run_number, "run_number/I");
    Tree->Branch("lumi", &lumi, "lumi/I");

    Tree->Branch("vertex_size", &vertex_size, "vertex_size/I");
    Tree->Branch("passTrigger", &passTrigger, "passTrigger/B");

    Tree->Branch("mu1_pt", &mu1_pt, "mu1_pt/D"); // muon
    Tree->Branch("mu1_eta", &mu1_eta, "mu1_eta/D");
    Tree->Branch("mu1_phi", &mu1_phi, "mu1_phi/D");
    Tree->Branch("mu1_mass", &mu1_mass, "mu1_mass/D");

    Tree->Branch("amu1_pt", &amu1_pt, "amu1_pt/D"); // anti-muon
    Tree->Branch("amu1_eta", &amu1_eta, "amu1_eta/D");
    Tree->Branch("amu1_phi", &amu1_phi, "amu1_phi/D");
    Tree->Branch("amu1_mass", &amu1_mass, "amu1_mass/D");

    Tree->Branch("UpsilonReco1_pt", &UpsilonReco1_pt, "UpsilonReco1_pt/D");
    Tree->Branch("UpsilonReco1_eta", &UpsilonReco1_eta, "UpsilonReco1_eta/D");
    Tree->Branch("UpsilonReco1_phi", &UpsilonReco1_phi, "UpsilonReco1_phi/D");
    Tree->Branch("UpsilonReco1_mass", &UpsilonReco1_mass, "UpsilonReco1_mass/D");
    Tree->Branch("UpsilonReco1_rapidity", &UpsilonReco1_rapidity, "UpsilonReco1_rapidity/D");

    Tree->Branch("is_Upsilonprompt", &is_Upsilonprompt, "is_Upsilonprompt/B");

    Tree->Branch("Upsilon1_x", &Upsilon1_x, "Upsilon1_x/D");
    Tree->Branch("Upsilon1_y", &Upsilon1_y, "Upsilon1_y/D");

    Tree->Branch("PV_x", &PV_x, "PV_x/D");
    Tree->Branch("PV_y", &PV_y, "PV_y/D");
    Tree->Branch("Ctau_ok", &Ctau_ok, "Ctau_ok/D");

    Tree4 = fs->make<TTree>("tree4", "tree4");

    // Event and run info
    Tree4->Branch("event_number", &event_number, "event_number/I");
    Tree4->Branch("run_number", &run_number, "run_number/I");
    Tree4->Branch("lumi", &lumi, "lumi/I");

    // Particle info (Pis, Pi, K, D0, DS)
    Tree4->Branch("Pis_pt", &Pis_pt, "Pis_pt/D");
    Tree4->Branch("Pis_eta", &Pis_eta, "Pis_eta/D");
    Tree4->Branch("Pis_phi", &Pis_phi, "Pis_phi/D");

    Tree4->Branch("Pi_pt", &Pi_pt, "Pi_pt/D");
    Tree4->Branch("Pi_eta", &Pi_eta, "Pi_eta/D");
    Tree4->Branch("Pi_phi", &Pi_phi, "Pi_phi/D");

    Tree4->Branch("K_pt", &K_pt, "K_pt/D");
    Tree4->Branch("K_eta", &K_eta, "K_eta/D");
    Tree4->Branch("K_phi", &K_phi, "K_phi/D");

    Tree4->Branch("D0_pt", &D0_pt, "D0_pt/D");
    Tree4->Branch("D0_eta", &D0_eta, "D0_eta/D");
    Tree4->Branch("D0_phi", &D0_phi, "D0_phi/D");
    Tree4->Branch("D0_mass_reco", &D0_mass_reco, "D0_mass_reco/D");
    Tree4->Branch("D0_rapidity", &D0_rapidity, "D0_rapidity/D");

    Tree4->Branch("DS_pt", &DS_pt, "DS_pt/D");
    Tree4->Branch("DS_eta", &DS_eta, "DS_eta/D");
    Tree4->Branch("DS_phi", &DS_phi, "DS_phi/D");
    Tree4->Branch("DS_mass_reco", &DS_mass_reco, "DS_mass_reco/D");
    Tree4->Branch("DS_rapidity", &DS_rapidity, "DS_rapidity/D");

    Tree4->Branch("Delta_mass", &Delta_mass, "Delta_mass/D");

    // Iterators and vertex info
    Tree4->Branch("Kiter", &Kiter, "Kiter/I");
    Tree4->Branch("Piiter", &Piiter, "Piiter/I");
    Tree4->Branch("Pisiter", &Pisiter, "Pisiter/I");

    Tree4->Branch("numberValidHitsTrack1", &numberValidHitsTrack1, "numberValidHitsTrack1/I");
    Tree4->Branch("numberValidHitsTrack2", &numberValidHitsTrack2, "numberValidHitsTrack2/I");
    Tree4->Branch("numberValidHitsTrack3", &numberValidHitsTrack3, "numberValidHitsTrack3/I");

    Tree4->Branch("CL_vertex", &CL_vertex, "CL_vertex/D");

    Tree4->Branch("L_abs", &L_abs, "L_abs/D");
    Tree4->Branch("L_sigma", &L_sigma, "L_sigma/D");
    Tree4->Branch("cos_phi", &cos_phi, "cos_phi/D");

    Tree4->Branch("vertex_size", &vertex_size, "vertex_size/I");
    Tree4->Branch("passTrigger", &passTrigger, "passTrigger/B");

    // Track info
    Tree4->Branch("trackSlow_pt", &trackSlow_pt, "trackSlow_pt/D");
    Tree4->Branch("trackSlow_eta", &trackSlow_eta, "trackSlow_eta/D");
    Tree4->Branch("trackSlow_phi", &trackSlow_phi, "trackSlow_phi/D");
    Tree4->Branch("trackSlow_charge", &trackSlow_charge, "trackSlow_charge/D");

    Tree4->Branch("track1_pt", &track1_pt, "track1_pt/D");
    Tree4->Branch("track1_eta", &track1_eta, "track1_eta/D");
    Tree4->Branch("track1_phi", &track1_phi, "track1_phi/D");
    Tree4->Branch("track1_charge", &track1_charge, "track1_charge/D");

    Tree4->Branch("track2_pt", &track2_pt, "track2_pt/D");
    Tree4->Branch("track2_eta", &track2_eta, "track2_eta/D");
    Tree4->Branch("track2_phi", &track2_phi, "track2_phi/D");
    Tree4->Branch("track2_charge", &track2_charge, "track2_charge/D");

    /*TreeTeste = fs->make<TTree>("TreeTeste", "TreeTeste");

    TreeTeste->Branch("event_number", &event_number);
    TreeTeste->Branch("run_number", &run_number);
    TreeTeste->Branch("lumi", &lumi, "lumi/I");
    TreeTeste->Branch("nvtx", &nvtx, "nvtx/I");
    TreeTeste->Branch("ntrk", &ntrk, "ntrk/I");

    TreeTeste2 = fs->make<TTree>("TreeTeste2", "TreeTeste2");

    TreeTeste2->Branch("vtx_z", &vtx_z, "vtx_z/D");

    TreeTeste3 = fs->make<TTree>("TreeTeste3", "TreeTeste3");

    TreeTeste3->Branch("trk_n_hits", &trk_n_hits, "trk_n_hits/I");
    TreeTeste3->Branch("trk_n_valid_hits", &trk_n_valid_hits, "trk_n_valid_hits/I");
    TreeTeste3->Branch("trk_charge", &trk_charge, "trk_charge/I");
    TreeTeste3->Branch("trk_pt", &trk_pt, "trk_pt/D");
    TreeTeste3->Branch("trk_eta", &trk_eta, "trk_eta/D");
    TreeTeste3->Branch("trk_phi", &trk_phi, "trk_phi/D");
    TreeTeste3->Branch("trk_dxy", &trk_dxy, "trk_dxy/D");
    TreeTeste3->Branch("trk_dz", &trk_dz, "trk_dz/D");
    TreeTeste3->Branch("trk_chi2_ndof", &trk_chi2_ndof, "trk_chi2_ndof/D");*/

    ///////////////////////
    /////// GEN ///////////
    ///////////////////////


    TreeGen = fs->make<TTree>("treeGen", "treeGen");

    TreeGen->Branch("event_number", &event_number, "event_number/I");
    TreeGen->Branch("run_number", &run_number, "run_number/I");
    TreeGen->Branch("lumi", &lumi, "lumi/I");

    TreeGen->Branch("muon_gen_pt", &muon_gen_pt, "muon_gen_pt/D"); // muon
    TreeGen->Branch("muon_gen_phi", &muon_gen_phi, "muon_gen_phi/D");
    TreeGen->Branch("muon_gen_eta", &muon_gen_eta, "muon_gen_eta/D");
    TreeGen->Branch("muon_gen_ch", &muon_gen_ch, "muon_gen_ch/I");
    TreeGen->Branch("muon_gen_vtxZ", &muon_gen_vtxZ, "muon_gen_vtxZ/D");
    TreeGen->Branch("NMuonGen", &NMuonGen, "NMuonGen/I");

    TreeGen->Branch("amuon_gen_pt", &amuon_gen_pt, "amuon_gen_pt/D"); // anti-muon
    TreeGen->Branch("amuon_gen_phi", &amuon_gen_phi, "amuon_gen_phi/D");
    TreeGen->Branch("amuon_gen_eta", &amuon_gen_eta, "amuon_gen_eta/D");
    TreeGen->Branch("amuon_gen_ch", &amuon_gen_ch, "amuon_gen_ch/I");
    TreeGen->Branch("amuon_gen_vtxZ", &amuon_gen_vtxZ, "amuon_gen_vtxZ/D");
    TreeGen->Branch("NaMuonGen", &NaMuonGen, "NaMuonGen/I");

    TreeGen->Branch("upsilon_gen_pt", &upsilon_gen_pt, "upsilon_gen_pt/D"); // upsilon
    TreeGen->Branch("upsilon_gen_phi", &upsilon_gen_phi, "upsilon_gen_phi/D");
    TreeGen->Branch("upsilon_gen_eta", &upsilon_gen_eta, "upsilon_gen_eta/D");
    TreeGen->Branch("upsilon_gen_mass", &upsilon_gen_mass, "upsilon_gen_mass/D");
    TreeGen->Branch("upsilon_gen_vtxZ", &upsilon_gen_vtxZ, "upsilon_gen_vtxZ/D");
    TreeGen->Branch("upsilon_gen_rapidity", &upsilon_gen_rapidity, "upsilon_gen_rapidity/D");
    TreeGen->Branch("upsilon_gen_status", &upsilon_gen_status, "upsilon_gen_status/I");
    TreeGen->Branch("upsilon_gen_mother_pdgId", &upsilon_gen_mother_pdgId, "upsilon_gen_mother_pdgId/I");
    TreeGen->Branch("upsilon_gen_daughter_pdgId_1", &upsilon_gen_daughter_pdgId_1, "upsilon_gen_daughter_pdgId_1/I");
    TreeGen->Branch("upsilon_gen_daughter_pdgId_2", &upsilon_gen_daughter_pdgId_2, "upsilon_gen_daughter_pdgId_2/I");
    TreeGen->Branch("NupsilonGen", &NupsilonGen, "NupsilonGen/I");

    TreeGen->Branch("dstar_gen_pt", &dstar_gen_pt, "dstar_gen_pt/D"); // dstar
    TreeGen->Branch("dstar_gen_phi", &dstar_gen_phi, "dstar_gen_phi/D");
    TreeGen->Branch("dstar_gen_eta", &dstar_gen_eta, "dstar_gen_eta/D");
    TreeGen->Branch("dstar_gen_mass", &dstar_gen_mass, "dstar_gen_mass/D");
    TreeGen->Branch("dstar_gen_ch", &dstar_gen_ch, "dstar_gen_ch/I");
    TreeGen->Branch("dstar_gen_vtxZ", &dstar_gen_vtxZ, "dstar_gen_vtxZ/D");
    TreeGen->Branch("dstar_gen_rapidity", &dstar_gen_rapidity, "dstar_gen_rapidity/D");
    TreeGen->Branch("dstar_gen_status", &dstar_gen_status, "dstar_gen_status/I");
    TreeGen->Branch("dstar_gen_mother_pdgId", &dstar_gen_mother_pdgId, "dstar_gen_mother_pdgId/I");
    TreeGen->Branch("NdstarGen", &NdstarGen, "NdstarGen/I");

    TreeGen->Branch("dzero_gen_pt", &dzero_gen_pt, "dzero_gen_pt/D"); // dzero
    TreeGen->Branch("dzero_gen_phi", &dzero_gen_phi, "dzero_gen_phi/D");
    TreeGen->Branch("dzero_gen_eta", &dzero_gen_eta, "dzero_gen_eta/D");
    TreeGen->Branch("dzero_gen_mass", &dzero_gen_mass, "dzero_gen_mass/D");
    TreeGen->Branch("dzero_gen_vtxZ", &dzero_gen_vtxZ, "dzero_gen_vtxZ/D");
    TreeGen->Branch("dzero_gen_rapidity", &dzero_gen_rapidity, "dzero_gen_rapidity/D");
    TreeGen->Branch("NdzeroGen", &NdzeroGen, "NdzeroGen/I");

    TreeGen->Branch("pislow_gen_pt", &pislow_gen_pt, "pislow_gen_pt/D"); // pislow
    TreeGen->Branch("pislow_gen_phi", &pislow_gen_phi, "pislow_gen_phi/D");
    TreeGen->Branch("pislow_gen_eta", &pislow_gen_eta, "pislow_gen_eta/D");
    TreeGen->Branch("pislow_gen_mass", &pislow_gen_mass, "pislow_gen_mass/D");
    TreeGen->Branch("pislow_gen_ch", &pislow_gen_ch, "pislow_gen_ch/I");
    TreeGen->Branch("pislow_gen_vtxZ", &pislow_gen_vtxZ, "pislow_gen_vtxZ/D");
    TreeGen->Branch("NpislowGen", &NpislowGen, "NpislowGen/I");

    ///////////////////////
    /////// END GEN ///////
    ///////////////////////

    //tracks_ = consumes<reco::TrackCollection>(edm::InputTag("generalTracks"));
    //hVtx_ = consumes<std::vector<reco::Vertex>>(edm::InputTag("offlinePrimaryVertices"));
    //muonCollToken = consumes<reco::MuonCollection>(edm::InputTag("muons"));

    tracks_ = consumes<pat::PackedCandidateCollection>(edm::InputTag("packedPFCandidates"));
    hVtx_ = consumes<std::vector<reco::Vertex>>(edm::InputTag("offlineSlimmedPrimaryVertices"));
    muonCollToken = consumes<pat::MuonCollection>(edm::InputTag("slimmedMuons"));
    beamSpotHandle_ = consumes<reco::BeamSpot>(edm::InputTag("offlineBeamSpot"));
    trigger = consumes<edm::TriggerResults>(edm::InputTag("TriggerResults", "", "HLT"));
    genCollToken = consumes<pat::PackedGenParticleCollection>(edm::InputTag("packedGenParticles"));
    genToken_ = consumes<reco::GenParticleCollection>(edm::InputTag("prunedGenParticles"));
    //genToken_ = consumes<reco::GenParticleCollection>(edm::InputTag("genParticles"));
    l1MuonCollToken = consumes<BXVector<l1t::Muon>>(edm::InputTag("gmtStage2Digis:Muon"));
    transientTrackToken_ = esConsumes<TransientTrackBuilder, TransientTrackRecord>(edm::ESInputTag("", "TransientTrackBuilder"));
}

testDStarUpsilon_miniAOD::~testDStarUpsilon_miniAOD()
{
    // do anything here that needs to be done at desctruction time
    // (e.g. close files, deallocate resources etc.)
    //
    // please remove this method altogether if it would be left empty
}

//
// member functions
//

// ------------ method called for each event  ------------
void testDStarUpsilon_miniAOD::analyze(const edm::Event &iEvent, const edm::EventSetup &iSetup)
{

    using namespace edm;
    using namespace std;
    using namespace reco;
    using namespace pat;

    using MuonPair = std::pair<size_t, size_t>;
    std::unordered_set<MuonPair, pair_hash> usedMuonPairs;

//    edm::Handle<reco::TrackCollection> tracks;
//    iEvent.getByToken(tracks_, tracks);

    edm::Handle<pat::PackedCandidateCollection> tracks;
    iEvent.getByToken(tracks_, tracks);

    reco::BeamSpot beamSpot;
    edm::Handle<reco::BeamSpot> beamSpotHandle;
    iEvent.getByToken(beamSpotHandle_, beamSpotHandle);

    const TransientTrackBuilder &theB = iSetup.getData(transientTrackToken_);

    // from J/psi

    edm::Handle<vector<pat::Muon>> muons;
    iEvent.getByToken(muonCollToken, muons);

//    edm::Handle<vector<reco::Muon>> muons;
//    iEvent.getByToken(muonCollToken, muons);

    bool muonsize_minimum = false;

    if (muons->size() > 1)
    {
        muonsize_minimum = true;
    }

    edm::Handle<pat::PackedGenParticleCollection> genColl;
    iEvent.getByToken(genCollToken, genColl);

    edm::Handle<reco::GenParticleCollection> genParticles;
    iEvent.getByToken(genToken_, genParticles);

    ///////////////////////
    /////// GEN ///////////
    ///////////////////////

    NMuonGen = 0;
    NaMuonGen = 0;
    NupsilonGen = 0;
    NdstarGen = 0;
    NdzeroGen = 0;
    NpislowGen = 0;
    bool dstar_real = false;
    bool upsilon_real = false;
    bool dzero_real = false;

    for(size_t i=0; i< genParticles->size(); i++){
        const GenParticle & p = (*genParticles).at(i);

        if(fabs(p.pdgId()) == 553 &&  p.numberOfDaughters()==2){
            upsilon_real = true;
	    upsilon_gen_mother_pdgId = p.mother()->pdgId();
	    upsilon_gen_daughter_pdgId_1 = p.daughter(0)->pdgId();
	    upsilon_gen_daughter_pdgId_2 = p.daughter(1)->pdgId();
	    upsilon_gen_pt = p.pt();
            upsilon_gen_phi = p.phi();
            upsilon_gen_eta = p.eta();
            upsilon_gen_rapidity = p.rapidity();
            upsilon_gen_status = p.status();
            upsilon_gen_mass = p.mass();
            upsilon_gen_vtxZ = p.vertex().z();
            NupsilonGen++;
            if(p.daughter(0)->pdgId()==13 && p.daughter(1)->pdgId()== -13){
                muon_gen_pt = p.daughter(0)->pt();
                muon_gen_phi = p.daughter(0)->phi();
                muon_gen_eta = p.daughter(0)->eta();
                muon_gen_ch = p.daughter(0)->charge();
                muon_gen_vtxZ = p.daughter(0)->vertex().z();
                amuon_gen_pt = p.daughter(1)->pt();
                amuon_gen_phi = p.daughter(1)->phi();
                amuon_gen_eta = p.daughter(1)->eta();
                amuon_gen_ch = p.daughter(1)->charge();
                amuon_gen_vtxZ = p.daughter(1)->vertex().z();
                NMuonGen++;
                NaMuonGen++;
            }
            if(p.daughter(1)->pdgId()==13 && p.daughter(0)->pdgId()== -13){
                muon_gen_pt = p.daughter(1)->pt();
                muon_gen_phi = p.daughter(1)->phi();
                muon_gen_eta = p.daughter(1)->eta();
                muon_gen_ch = p.daughter(1)->charge();
                muon_gen_vtxZ = p.daughter(1)->vertex().z();
                amuon_gen_pt = p.daughter(0)->pt();
                amuon_gen_phi = p.daughter(0)->phi();
                amuon_gen_eta = p.daughter(0)->eta();
                amuon_gen_ch = p.daughter(0)->charge();
                amuon_gen_vtxZ = p.daughter(0)->vertex().z();
                NMuonGen++;
                NaMuonGen++;
            }
                        
        }

        if(fabs(p.pdgId()) == 413 &&  p.numberOfDaughters()==2){
	    dstar_real = true;
            dstar_gen_pt = p.pt();
            dstar_gen_phi = p.phi();
            dstar_gen_eta = p.eta();
            dstar_gen_mass = p.mass();
            dstar_gen_rapidity = p.rapidity();
            dstar_gen_status = p.status();
	    dstar_gen_mother_pdgId = p.mother()->pdgId();
            dstar_gen_ch = p.charge();
            dstar_gen_vtxZ = p.vertex().z();
            NdstarGen++;
            if(fabs(p.daughter(0)->pdgId()) == 421 && fabs(p.daughter(1)->pdgId()) == 211){
                dzero_real = true;
		dzero_gen_pt = p.daughter(0)->pt();
                dzero_gen_phi = p.daughter(0)->phi();
                dzero_gen_eta = p.daughter(0)->eta();
                dzero_gen_mass = p.daughter(0)->mass();
                dzero_gen_rapidity = p.daughter(0)->rapidity();
                dzero_gen_vtxZ = p.daughter(0)->vertex().z();
                pislow_gen_pt = p.daughter(1)->pt();
                pislow_gen_phi = p.daughter(1)->phi();
                pislow_gen_eta = p.daughter(1)->eta();
                pislow_gen_mass = p.daughter(1)->mass();
                pislow_gen_ch = p.daughter(1)->charge();
                pislow_gen_vtxZ = p.daughter(1)->vertex().z();
                NdzeroGen++;
                NpislowGen++;
            }
            if(fabs(p.daughter(1)->pdgId()) == 421 && fabs(p.daughter(0)->pdgId()) == 211){
		dzero_real = true;
                dzero_gen_pt = p.daughter(1)->pt();
                dzero_gen_phi = p.daughter(1)->phi();
                dzero_gen_eta = p.daughter(1)->eta();
                dzero_gen_mass = p.daughter(1)->mass();
                dzero_gen_rapidity = p.daughter(1)->rapidity();
                dzero_gen_vtxZ = p.daughter(1)->vertex().z();
                pislow_gen_pt = p.daughter(0)->pt();
                pislow_gen_phi = p.daughter(0)->phi();
                pislow_gen_eta = p.daughter(0)->eta();
                pislow_gen_mass = p.daughter(0)->mass();
                pislow_gen_ch = p.daughter(0)->charge();
                pislow_gen_vtxZ = p.daughter(0)->vertex().z();
                NdzeroGen++;
                NpislowGen++;
            }
                        
        }

    }
    event_number = iEvent.id().event();
    run_number = iEvent.id().run();
    lumi = iEvent.id().luminosityBlock();

    //if(dstar_real == true && upsilon_real == true && dzero_real == true)TreeGen->Fill();

    ///////////////////////
    /////// END GEN ///////
    ///////////////////////

    // *******
    // TRIGGER
    // *******

    edm::Handle<edm::TriggerResults> trigResults;
    iEvent.getByToken(trigger, trigResults);

    const edm::TriggerNames &names = iEvent.triggerNames(*trigResults);
    bool passTrig = false;
    // bool mc = false;

    for (unsigned int i = 0; i < names.size(); i++)
    {
        if (names.triggerName(i).find("HLT_Dimuon24_Upsilon_noCorrL1_v"))
        {
            if (trigResults->accept(names.triggerIndex(names.triggerName(i))))
            {
                passTrig = true;
            }
        }
    }

    /*event_number = iEvent.id().event();
    run_number = iEvent.id().run();
    lumi = iEvent.id().luminosityBlock();*/

    // ******
    // VERTEX
    // ******

    // from J/psi

    edm::Handle<std::vector<reco::Vertex>> hVtx;
    iEvent.getByToken(hVtx_, hVtx);
    reco::Vertex primVertex;
    if (hVtx->size() > 0)
    {
        TransientVertex v;
        reco::Vertex primaryVertex;
        reco::Vertex primVertex_tmp;
        bool goodvertex = false;

        double bsx = 0, bsy = 0, bsz = 0;
        if (beamSpotHandle.isValid())
        {
            beamSpot = *beamSpotHandle;
            bsx = beamSpot.x0();
            bsy = beamSpot.y0();
            bsz = beamSpot.z0();
        }

        GlobalPoint BeamSpotGP(bsx, bsy, bsz);
        primaryVertex = hVtx->at(0);
        //nvtx = hVtx->size();
        for (unsigned int t = 0; t < hVtx->size(); t++)
        {
            primVertex_tmp = hVtx->at(t);
            //vtx_z = hVtx->at(t).z();
            //TreeTeste2->Fill();
            if (!primVertex_tmp.isFake() && primVertex_tmp.isValid() && primVertex_tmp.ndof() > 4 && fabs(primVertex_tmp.z() - bsz) < 10)
            {
                goodvertex = true;
                primaryVertex = primVertex_tmp;
                break;
            }
        }

        if (!goodvertex || !passTrig || !muonsize_minimum) 
            return; // overall condition

        // J/psi reconstruction

        /////////////////////////////////////////////////
        // Dimuon pairs /////////////////////////////////
        /////////////////////////////////////////////////

        double somma_ptVertex = 0;
        for (std::vector<TrackBaseRef>::const_iterator tracks = primaryVertex.tracks_begin(); tracks != primaryVertex.tracks_end(); ++tracks)
        {
            const reco::Track *track = tracks->get();
            somma_ptVertex += track->pt();
        }

        std::vector<pat::Muon> muonsPositiveCharge;
        std::vector<pat::Muon> muonsNegativeCharge;
        pat::Muon highestPtMuPlus1;
        pat::Muon highestPtMuMinus1;
        pat::Muon highestPtMuPlus2;
        pat::Muon highestPtMuMinus2;
        vector<pat::PackedCandidate> myvector;

/*        std::vector<reco::Muon> muonsPositiveCharge;
        std::vector<reco::Muon> muonsNegativeCharge;
        reco::Muon highestPtMuPlus1;
        reco::Muon highestPtMuMinus1;
        reco::Muon highestPtMuPlus2;
        reco::Muon highestPtMuMinus2;
        vector<reco::Track> myvector;*/

        TLorentzVector Upsilon_candidate;
        std::vector<TLorentzVector> Upsilonvector;

        std::vector<reco::TransientTrack> tks2;

        std::vector<reco::TransientTrack> tks2_save1;
        std::vector<reco::TransientTrack> tks2_save2;

        std::vector<reco::TransientTrack> tks2_save3;

        reco::TransientTrack transientMuonTrack;
        reco::TransientTrack transientMuonTrack2;

        TransientVertex v2;
        TransientVertex v2_check;
        std::vector<double> vUpsilon1;
        std::vector<double> vUpsilon2;
        int sameVertex = 0;
        bool goodtracks = false;

        bool first_found = false;

        std::vector<reco::TransientTrack> combinedTracks;

        reco::TransientTrack Ktrans;
        reco::TransientTrack pitrans;
        reco::TransientTrack pistrans;
        reco::TransientTrack pislowtrack;
        std::vector<reco::TransientTrack> tks0;

        edm::Handle<edm::TriggerResults> trigResults;
        iEvent.getByToken(trigger, trigResults);

        reco::Track tr1;
        reco::Track tr2;
        reco::Track goodTrack1;
        reco::Track goodTrack2;
        reco::Track tr3;

        TLorentzVector Kvector;
        TLorentzVector Pivector;
        TLorentzVector D0vector;
        TLorentzVector Pisvector;
        TLorentzVector DSvector;

        double pion_mass = 139.57039 / 1000.;
        double kaon_mass = 493.677 / 1000.;
        double D0_mass = 1.864841;

        int ntracks = 0;
        double inv_mass1 = 0;
        double inv_mass2 = 0;
        double sigma_L = 0;
        bool goodDstarcandidate = false;
        //bool goodD0candidate = false;
        double deriv[3];
        double cov_sv[3][3];
        double cov_pv[3][3];
        double Lsusigma = 0, xprim = 0, yprim = 0, zprim = 0, xsec = 0, ysec = 0, zsec = 0, dx = 0, dy = 0, dz = 0, px = 0, py = 0, pz = 0, pi = 0, cosphi = 0, L = 0;
        double diff_mass = 100;
        double diff_mass_max = 0.2;

        std::unordered_set<MuonPair, pair_hash> usedMuonPairs;
        std::unordered_set<int> usedMuons;

        for (auto mup = muons->cbegin(); mup != muons->cend(); ++mup)
        {
            // bool muon::isSoftMuon(, const reco::Vertex & vtx);

            if (!muon::isSoftMuon(*mup, primaryVertex))
                continue;
            if (not(mup->charge() > 0))
                continue;
            if (mup->pt() < 2.8)
//            if (mup->pt() < 2.8 && fabs(mup->eta()) > 2.4)
                continue;

            for (auto mum = muons->cbegin(); mum != muons->cend(); ++mum)
            {
                if (!muon::isSoftMuon(*mum, primaryVertex))
                    continue;
                if (not(mum->charge() < 0))
                    continue;
                if (mum->pt() < 2.8)
//                if (mum->pt() < 2.8 && fabs(mum->eta()) > 2.4)
                    continue;

                int mupIndex = std::distance(muons->cbegin(), mup);
                int mumIndex = std::distance(muons->cbegin(), mum);

                // Controlliamo se uno dei muoni è già stato utilizzato
                if (usedMuons.count(mupIndex) > 0 || usedMuons.count(mumIndex) > 0)
                    continue;

                // Controllo se la coppia attuale è già stata usata
                auto currentPair = std::make_pair(mupIndex, mumIndex);
                if (usedMuonPairs.count(currentPair) > 0)
                    continue;

                // Codice per la coppia di muoni
                TLorentzVector muPlus, muMinus;
                muPlus.SetPtEtaPhiM(mup->pt(), mup->eta(), mup->phi(), mup->mass());
                muMinus.SetPtEtaPhiM(mum->pt(), mum->eta(), mum->phi(), mum->mass());

                double diMuonRecMass = (mup->p4() + mum->p4()).M();
                double diMuonRecEta = (mup->p4() + mum->p4()).Eta();
                double diMuonRecPt = (mup->p4() + mum->p4()).Pt();

                int total_charge = 1;
                if (mup->charge() + mum->charge() == 0)
                {
                    total_charge = 0;
                }

                if (diMuonRecMass >= 9.0 && diMuonRecMass <= 9.8 && diMuonRecPt > 2.9 && total_charge == 0)
//                if (diMuonRecMass >= 9.0 && diMuonRecMass <= 9.8 && fabs(diMuonRecEta) < 2.4 && diMuonRecPt > 2.9 && total_charge == 0)
                {

                    goodtracks = true;
                    sameVertex = 0;
                    reco::TrackRef muonTrack = mup->track();
                    reco::TrackRef muonTrack2 = mum->track();
                    transientMuonTrack = ((theB).build(muonTrack));
                    transientMuonTrack2 = ((theB).build(muonTrack2));

                    tks2.clear();
                    tks2.push_back(transientMuonTrack);
                    tks2.push_back(transientMuonTrack2);

                    if (tks2.size() > 1)
                    {
                        KalmanVertexFitter kalman(true);
                        if (goodtracks)
                        {
                            v2 = kalman.vertex(tks2);
                            if (v2.isValid())
                            {
                                sameVertex++;
                                CL = TMath::Prob(v2.totalChiSquared(), (int)v2.degreesOfFreedom());
                                CL_vertex = CL;

                                if (CL > 0.01)
                                {

                                    if (first_found == false)
                                    {
                                        tks2_save1.clear();
                                        tks2_save1.push_back(transientMuonTrack);
                                        tks2_save1.push_back(transientMuonTrack2);

                                        vUpsilon1.push_back(v2.position().x());
                                        vUpsilon1.push_back(v2.position().y());
                                        vUpsilon1.push_back(v2.position().z());

                                        first_found = true;
                                        // Aggiungiamo gli indici dei muoni e la coppia all'insieme degli usati
                                        usedMuons.insert(mupIndex);
                                        usedMuons.insert(mumIndex);
                                        usedMuonPairs.insert(currentPair);

                                        Upsilon_candidate = muPlus + muMinus;
                                        Upsilonvector.push_back(Upsilon_candidate);
                                        mu1_pt = muMinus.Pt();
                                        mu1_eta = muMinus.Eta();
                                        mu1_phi = muMinus.Phi();
                                        mu1_mass = muMinus.M();
                                        amu1_pt = muPlus.Pt();
                                        amu1_eta = muPlus.Eta();
                                        amu1_phi = muPlus.Phi();
                                        amu1_mass = muPlus.M();
                                        UpsilonReco1_pt = Upsilon_candidate.Pt();
                                        UpsilonReco1_eta = Upsilon_candidate.Eta();
                                        UpsilonReco1_rapidity = Upsilon_candidate.Rapidity();
                                        UpsilonReco1_phi = Upsilon_candidate.Phi();
                                        UpsilonReco1_mass = Upsilon_candidate.M();

                                        x_diff = v2.position().x() - primaryVertex.position().x();
                                        y_diff = v2.position().y() - primaryVertex.position().y();
                                        // r_xy = sqrt(x_diff * x_diff + y_diff * y_diff);
                                        UpsilonReco1_px = UpsilonReco1_pt * cos(UpsilonReco1_phi);
                                        UpsilonReco1_py = UpsilonReco1_pt * sin(UpsilonReco1_phi);
                                        scalar_prod1 = UpsilonReco1_px * x_diff + UpsilonReco1_py * y_diff;
                                        L_xy = scalar_prod1 * UpsilonReco1_pt / std::abs(UpsilonReco1_pt);
                                        ctau = L_xy * UpsilonReco1_mass / UpsilonReco1_pt;
                                        is_Upsilonprompt = (ctau < 0.2 && ctau > -0.05);

                                        PV_x = primaryVertex.position().x();
                                        PV_y = primaryVertex.position().y();

                                        Upsilon1_x = v2.position().x();
                                        Upsilon1_y = v2.position().y();

                                        Ctau_ok = ctau;
                                        combinedTracks.push_back(tks2_save1[0]);
                                    }
                                    else if (first_found == true)
                                    {
                                        continue;
                                    }
                                } // CL > 0.01
                            } // v2.isValid()
                        } // goodtracks
                    }
                } // Upsilon mass
            } // mum
        } // mup
	myvector.clear();

        for (pat::PackedCandidateCollection::const_iterator track0 = tracks->begin(); track0 != tracks->end(); ++track0)
        {
//          for (reco::TrackCollection::const_iterator track0 = tracks->begin(); track0 != tracks->end(); ++track0)
//          {
            ntracks++;
            //pttracks = pttracks + track0->pt();
            /*trk_charge = track0->charge();
                trk_pt = -9;
                trk_eta = -9;
                trk_phi = -9;
                trk_dxy = -9;
                trk_dz = -9;
                trk_chi2_ndof = -9;
                trk_n_hits = -9;
                trk_n_valid_hits = -9;
		if (track0->charge() != 0 && track0->hasTrackDetails())
                {
		trk_pt = track0->pseudoTrack().pt();
                trk_eta = track0->pseudoTrack().eta();
                trk_phi = track0->pseudoTrack().phi();
                trk_dxy = track0->pseudoTrack().dxy();
                trk_dz = track0->pseudoTrack().dz();
                //trk_n_hits = track0->bestTrack()->numberOfHits();
                trk_chi2_ndof = track0->pseudoTrack().normalizedChi2();
                trk_n_valid_hits = track0->pseudoTrack().numberOfValidHits();*/
                //if ((track0->pt() > 0.7) && fabs(track0->dxy(primaryVertex.position())) < 0.1 && fabs(track0->dz(primaryVertex.position())) < 1)
                //TreeTeste3->Fill();
                if((track0->charge() != 0) && (track0->hasTrackDetails()) && (track0->bestTrack()->pt() > 0.7) && ( (track0->bestTrack()->chi2())/(track0->bestTrack()->ndof()) <= 2.5) && (track0->bestTrack()->numberOfValidHits() >= 5) && (track0->bestTrack()->hitPattern().numberOfValidPixelHits() >= 2) && fabs(track0->bestTrack()->dxy(primaryVertex.position())) < 0.1 && fabs(track0->bestTrack()->dz(primaryVertex.position())) < 1) {
//                if((track0->pt() > 0.7) && ( (track0->chi2())/(track0->ndof()) <= 2.5) && (track0->numberOfValidHits() >= 5) && (track0->hitPattern().numberOfValidPixelHits() >= 2) && fabs(track0->dxy(primaryVertex.position())) < 0.1 && fabs(track0->dz(primaryVertex.position())) < 1 && (track0->quality(Track::highPurity))) {
		// if((track0->pt() > 0.7) && fabs(track0->dxy(primaryVertex.position())) < 0.1 && fabs(track0->dz(primaryVertex.position())) < 1) {
                    myvector.push_back(*track0);
                 }
        }
        
        //ntrk = tracks->size();
        //TreeTeste->Fill();

        if (myvector.size() > 1)
        {
/*	        for (reco::TrackCollection::const_iterator track0 = myvector.begin(); track0 != myvector.end(); ++track0)
            {
                for (reco::TrackCollection::const_iterator track1 = track0 + 1; track1 != myvector.end(); ++track1)
                {
                    if (fabs(track0->vz() - track1->vz()) < 0.8 && track0->charge() + track1->charge() == 0)
                    {*/
            for (pat::PackedCandidateCollection::const_iterator track0 = myvector.begin(); track0 != myvector.end(); ++track0)
            {
                for (pat::PackedCandidateCollection::const_iterator track1 = track0 + 1; track1 != myvector.end(); ++track1)
                {
                    if (track0->hasTrackDetails() == true && track1->hasTrackDetails() == true && fabs(track0->bestTrack()->vz() - track1->bestTrack()->vz()) < 0.8 && track0->charge() + track1->charge() == 0)
                    {
                        goodtracks = false;
                        inv_mass1 = 0;
                        //tr1 = track0->pseudoPosDefTrack();
                        //tr2 = track1->pseudoPosDefTrack();
                        //tr1 = *track0;
                        //tr2 = *track1;
			            tr1 = *track0->bestTrack();
                        tr2 = *track1->bestTrack();
                        if ((track0->charge() == 1) && (track1->charge() == -1))
                        {
                            // D0
                            Kvector.SetPtEtaPhiM(track1->bestTrack()->pt(), track1->bestTrack()->eta(), track1->bestTrack()->phi(), kaon_mass);
                            Pivector.SetPtEtaPhiM(track0->bestTrack()->pt(), track0->bestTrack()->eta(), track0->bestTrack()->phi(), pion_mass);
                            //Kvector.SetPtEtaPhiM(track1->pt(), track1->eta(), track1->phi(), kaon_mass);
                            //Pivector.SetPtEtaPhiM(track0->pt(), track0->eta(), track0->phi(), pion_mass);
			                D0vector = Kvector + Pivector;
                            inv_mass1 = D0vector.M();
                            goodtracks = true;
                            // K_iteration = track1->originalAlgo();
                            // Pi_iteration = track->originalAlgo();
                            //goodTrack1 = *track0;
                            //goodTrack2 = *track1;
			                goodTrack1 = *track0->bestTrack();
                            goodTrack2 = *track1->bestTrack();
                            //goodTrack1 = track0->pseudoPosDefTrack();
                            //goodTrack2 = track1->pseudoPosDefTrack();
                            Ktrans = (theB).build(tr2);
                            pitrans = (theB).build(tr1);
                        }
                        else if ((track0->charge() == -1) && (track1->charge() == 1))
                        {
                            // Dbar0
                            Kvector.SetPtEtaPhiM(track0->bestTrack()->pt(), track0->bestTrack()->eta(), track0->bestTrack()->phi(), kaon_mass);
                            Pivector.SetPtEtaPhiM(track1->bestTrack()->pt(), track1->bestTrack()->eta(), track1->bestTrack()->phi(), pion_mass);
//			                Kvector.SetPtEtaPhiM(track0->pt(), track0->eta(), track0->phi(), kaon_mass);
//                          Pivector.SetPtEtaPhiM(track1->pt(), track1->eta(), track1->phi(), pion_mass);
                            //K_iteration = track->originalAlgo();
                            //Pi_iteration = track1->originalAlgo();
                            D0vector = Kvector + Pivector;
                            inv_mass1 = D0vector.M();
                            goodtracks = true;
                            //goodTrack1 = track0->pseudoPosDefTrack();
                            //goodTrack2 = track1->pseudoPosDefTrack();
//			                goodTrack1 = *track0;
//                          goodTrack2 = *track1;
                            goodTrack1 = *track0->bestTrack();
                            goodTrack2 = *track1->bestTrack();
                            Ktrans = (theB).build(tr1);
                            pitrans = (theB).build(tr2);
                        }
                        if (fabs(inv_mass1 - D0_mass) < 0.1)
                        {
                            CL = 0;
                            sameVertex = 0;
                            // ######### vertex fit ##########
                            tks0.clear();
                            tks0.push_back(Ktrans);
                            tks0.push_back(pitrans);
                            if (tks0.size() > 1)
                            {
                                KalmanVertexFitter kalman(true);
                                if (goodtracks)
                                {
                                    v = kalman.vertex(tks0);
                                    if (v.isValid())
                                    {
                                        sameVertex++;
                                        CL = 0;
                                        CL = TMath::Prob(v.totalChiSquared(), (int)v.degreesOfFreedom());
                                    }
                                }
                            }

                            if (sameVertex > 0 && CL > 0.01 && goodtracks == true)
                            {
                                xprim = primaryVertex.position().x();
                                yprim = primaryVertex.position().y();
                                zprim = primaryVertex.position().z();

                                xsec = v.position().x();
                                ysec = v.position().y();
                                zsec = v.position().z();

                                dx = xsec - xprim;
                                dy = ysec - yprim;
                                dz = zsec - zprim;
                                L_abs = sqrt(pow(dx, 2) + pow(dy, 2) + pow(dz, 2));

                                px = D0vector.Px();
                                py = D0vector.Py();
                                pz = D0vector.Pz();
                                pi = D0vector.P();
                                L = 0;
                                cosphi = (px * dx + py * dy + pz * dz) / (L_abs * pi);
                                cov_sv[0][0] = v.positionError().cxx();
                                cov_sv[1][0] = v.positionError().cyx();
                                cov_sv[2][0] = v.positionError().czx();
                                cov_sv[0][1] = cov_sv[1][0];
                                cov_sv[1][1] = v.positionError().cyy();
                                cov_sv[2][1] = v.positionError().czy();
                                cov_sv[0][2] = cov_sv[2][0];
                                cov_sv[1][2] = cov_sv[2][1];
                                cov_sv[2][2] = v.positionError().czz();

                                cov_pv[0][0] = primaryVertex.covariance(0, 0);
                                cov_pv[1][0] = primaryVertex.covariance(1, 0);
                                cov_pv[2][0] = primaryVertex.covariance(2, 0);
                                cov_pv[0][1] = cov_pv[1][0];
                                cov_pv[1][1] = primaryVertex.covariance(1, 1);
                                cov_pv[2][1] = primaryVertex.covariance(2, 1);
                                cov_pv[0][2] = cov_pv[2][0];
                                cov_pv[1][2] = cov_pv[2][1];
                                cov_pv[2][2] = primaryVertex.covariance(2, 2);
                                deriv[0] = dx / L_abs;
                                deriv[1] = dy / L_abs;
                                deriv[2] = dz / L_abs;

                                if (cosphi > 0.99)
                                {
                                    L = (px * dx + py * dy + pz * dz) / pi;
                                    sigma_L = 0;
                                    for (int m = 0; m < 3; ++m)
                                    {
                                        for (int n = 0; n < 3; ++n)
                                        {
                                            sigma_L += deriv[m] * deriv[n] * (cov_pv[m][n] + cov_sv[m][n]);
                                        }
                                    }
                                    sigma_L = sqrt(sigma_L);
                                    Lsusigma = L / sigma_L;
                                    if (Lsusigma > 3.)
                                    {
                                        if (D0vector.Pt() > 3.)
                                        {
                                            //goodD0candidate = true;

                                            Pi_pt = Pivector.Pt();
                                            Pi_eta = Pivector.Eta();
                                            Pi_phi = Pivector.Phi();

                                            K_pt = Kvector.Pt();
                                            K_eta = Kvector.Eta();
                                            K_phi = Kvector.Phi();

                                            D0_pt = D0vector.Pt();
                                            D0_eta = D0vector.Eta();
                                            D0_phi = D0vector.Phi();
                                            D0_rapidity = D0vector.Rapidity();
                                            D0_mass_reco = inv_mass1;

                                            CL_vertex = CL;
                                            cos_phi = cosphi;
                                            L_abs = L;
                                            L_sigma = Lsusigma;

                                            track1_pt = track0->bestTrack()->pt();
                                            track1_eta = track0->bestTrack()->eta();
                                            track1_phi = track0->bestTrack()->phi();
                                            track1_charge = track0->bestTrack()->charge();

                                            track2_pt = track1->bestTrack()->pt();
                                            track2_eta = track1->bestTrack()->eta();
                                            track2_phi = track1->bestTrack()->phi();
                                            track2_charge = track1->bestTrack()->charge();

                                            numberValidHitsTrack1 = track0->bestTrack()->numberOfValidHits();
                                            numberValidHitsTrack2 = track1->bestTrack()->numberOfValidHits();

//					                        for (reco::TrackCollection::const_iterator track3 = tracks->begin(); track3 != tracks->end(); ++track3)
//                                          {
                                            for (pat::PackedCandidateCollection::const_iterator track3 = tracks->begin(); track3 != tracks->end(); ++track3)
                                            {
                                                //if((track3->pt() > 0.1) && (track3->charge() != 0) && ( (track3->chi2())/(track3->ndof()) <= 3) && (track3->numberOfValidHits() >= 2) && fabs(track3->dxy(primaryVertex.position())/track3->dxyError()) < 3 && fabs(track3->dz(primaryVertex.position())/track3->dzError()) < 3){
                                                //if ((track3->hasTrackDetails() == true) && (track3->pt() > 0.1) && (track3->charge() != 0) && fabs(track3->dxy(primaryVertex.position()) / track3->dxyError()) < 3 && fabs(track3->dz(primaryVertex.position()) / track3->dzError()) < 3)
                                                if ((track3->hasTrackDetails() == true) && (track3->bestTrack()->pt() > 0.1) && (track3->charge() == 1) && ((track3->bestTrack()->chi2())/(track3->bestTrack()->ndof()) <= 3) && (track3->bestTrack()->numberOfValidHits() >= 2) && fabs(track3->bestTrack()->dxy(primaryVertex.position()) / track3->bestTrack()->dxyError()) < 3 && fabs(track3->bestTrack()->dz(primaryVertex.position()) / track3->bestTrack()->dzError()) < 3)
						                        {
						                            //if (track3->pt() != Pivector.Pt() && track3->eta() != Pivector.Eta())
                                                    //{
                                                    if (track3->bestTrack()->pt() != Pivector.Pt() && track3->bestTrack()->eta() != Pivector.Eta())
                                                    {
                                                        //Pisvector.SetPtEtaPhiM(track3->pt(), track3->eta(), track3->phi(), pion_mass);
							                            Pisvector.SetPtEtaPhiM(track3->bestTrack()->pt(), track3->bestTrack()->eta(), track3->bestTrack()->phi(), pion_mass);
                                                        // Pis_iteration = track3->originalAlgo();
                                                        DSvector = Pisvector + Kvector + Pivector;
                                                        inv_mass2 = DSvector.M();
                                                        if ((DSvector.Pt() > 4.))
                                                        {

                                                            if (fabs(DSvector.M() - D0vector.M()) < diff_mass_max)
                                                            {
                                                                diff_mass = fabs(DSvector.M() - D0vector.M());
                                                                //tr3 = *track3;
								                                tr3 = *track3->bestTrack();
                                                                //tr3 = track3->pseudoPosDefTrack();
                                                                pislowtrack = (theB).build(tr3);
                                                                combinedTracks.push_back(pislowtrack);
                                                                // std::cout<<"combinedTracks size: "<<combinedTracks.size()<<std::endl;

                                                                Pis_pt = Pisvector.Pt();
                                                                Pis_eta = Pisvector.Eta();
                                                                Pis_phi = Pisvector.Phi();
                                                                numberValidHitsTrack3 = track3->bestTrack()->numberOfValidHits();

                                    

                                                                DS_pt = DSvector.Pt();
                                                                DS_eta = DSvector.Eta();
                                                                DS_phi = DSvector.Phi();
                                                                DS_rapidity = DSvector.Rapidity();
                                                                DS_mass_reco = inv_mass2;

                                                                Delta_mass = diff_mass;
                                                                // std::cout<<""<<Delta_mass<<std::endl;
                                                                
                                                                vertex_size = hVtx->size();
                                                                cos_phi = (px * dx + py * dy + pz * dz) / (L_abs * pi);

                                                                x_p = xprim;
                                                                y_p = yprim;
                                                                z_p = zprim;

                                                                x_s = xsec;
                                                                y_s = ysec;
                                                                z_s = zsec;
                                                                L_sigma = L / sigma_L;
                                                                // event_number = iEvent.id().event();
                                                                //run_number = iEvent.id().run();
                                                                //lumi = iEvent.id().luminosityBlock();
                                                                sum_ptVertex = somma_ptVertex;
                                                                sum_ptVertex2 = pow(sum_ptVertex, 2);
                                                                passTrigger = passTrig;
                                                                goodDstarcandidate = true;
                                                                // std::cout << "goodDstarcandidate == true " << std::endl;
                                                            }
                                                        }
                                                    } // terza traccia != altre
                                                } // if terza traccia
                                            } // terza traccia
                                        } // pt D0
                                    }
                                } // cos phi positivo
                            } // CL SV
                        } // mass
                    } // total charge 0
                } // fortrack1
            } // for track
        } // myvector

        //if (first_found)
        //{
            //Tree->Fill();   // salva TODO J/ψ
        //}

	if(dstar_real == true && upsilon_real == true && dzero_real == true && first_found){

		TreeGen->Fill();
		Tree->Fill();

	}
	if(dstar_real == true && upsilon_real == true && dzero_real == true && goodDstarcandidate) Tree4->Fill();

//	if(dstar_real == true && upsilon_real == true && dzero_real == true && first_found && goodDstarcandidate){

        //if (first_found && goodDstarcandidate)
        ///{
            	//Tree4->Fill();  // salva só quando tiver D0

	//}
    }
}



// ------------ method called once each job just before starting event loop  ------------
void testDStarUpsilon_miniAOD::beginJob()
{
    // please remove this method if not needed
    edm::Service<TFileService> fs;
}

// ------------ method called once each job just after ending the event loop  ------------
void testDStarUpsilon_miniAOD::endJob()
{
    // please remove this method if not needed
}

void testDStarUpsilon_miniAOD::beginRun(edm::Run const &, edm::EventSetup const &)
{
}

// ------------ method called when ending the processing of a run  ------------
void testDStarUpsilon_miniAOD::endRun(edm::Run const &, edm::EventSetup const &)
{
}

// ------------ method called when starting to processes a luminosity block  ------------
void testDStarUpsilon_miniAOD::beginLuminosityBlock(edm::LuminosityBlock const &, edm::EventSetup const &)
{
}

// ------------ method called when ending the processing of a luminosity block  ------------
void testDStarUpsilon_miniAOD::endLuminosityBlock(edm::LuminosityBlock const &, edm::EventSetup const &)
{
}

// ------------ method fills 'descriptions' with the allowed parameters for the module  ------------
void testDStarUpsilon_miniAOD::fillDescriptions(edm::ConfigurationDescriptions &descriptions)
{
    // The following says we do not know what parameters are allowed so do no validation
    //  Please change this to state exactly what you do use, even if it is no parameters
    edm::ParameterSetDescription desc;
    desc.setUnknown();
    descriptions.addDefault(desc);

    // Specify that only 'tracks' is allowed
    // To use, remove the default given above and uncomment below
    // edm::ParameterSetDescription desc;
    // desc.addUntracked<edm::InputTag>("tracks", edm::InputTag("ctfWithMaterialTracks"));
    // descriptions.addWithDefaultLabel(desc);
}

// define this as a plug-in
DEFINE_FWK_MODULE(testDStarUpsilon_miniAOD);
