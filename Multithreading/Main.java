public class Main {
    public static void main(String[] args) throws InterruptedException {
        ResourcesExploiter resource = new ResourcesExploiter(0);

        var w1 = new ThreadedWorkerWithSync(resource);
        var w2 = new ThreadedWorkerWithSync(resource);
        var w3 = new ThreadedWorkerWithSync(resource);

        w1.start(); w2.start(); w3.start();
        w1.join(); w2.join(); w3.join();

        System.out.println("Kết quả rsc = " + resource.getRsc());
    }
}
