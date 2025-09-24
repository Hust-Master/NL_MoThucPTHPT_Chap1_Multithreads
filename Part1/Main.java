public class Main {
    public static void main(String[] args) throws InterruptedException {
        var resource = new ResourcesExploiterWithLock (0);

        var w1 = new ThreadedWorkerWithLock(resource);
        var w2 = new ThreadedWorkerWithLock(resource);
        var w3 = new ThreadedWorkerWithLock(resource);

        w1.start(); w2.start(); w3.start();
        w1.join(); w2.join(); w3.join();

        System.out.println("Kết quả rsc = " + resource.getRsc());
    }
}
