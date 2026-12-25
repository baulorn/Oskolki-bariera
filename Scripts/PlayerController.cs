using UnityEngine;

/// <summary>
/// Управление персонажем: движение влево/вправо, прыжок, проверка земли.
///
/// Установка:
/// 1. Повесьте скрипт на объект игрока.
/// 2. Добавьте на объект Rigidbody2D и Collider2D.
/// 3. Создайте пустой дочерний объект в ногах игрока и назначьте его в "groundCheck".
/// 4. Создайте слой "Ground", назначьте его платформам и выберите этот слой в "groundLayer".
/// 5. Убедитесь, что объекту игрока присвоен тег "Player".
/// </summary>
[RequireComponent(typeof(Rigidbody2D))]
[RequireComponent(typeof(Collider2D))]
public sealed class PlayerController : MonoBehaviour
{
    [Header("Movement")]
    [SerializeField] private float moveSpeed = 6f;
    [SerializeField] private float jumpForce = 10f;

    [Header("Ground Check")]
    [SerializeField] private Transform groundCheck;
    [SerializeField] private float groundCheckRadius = 0.2f;
    [SerializeField] private LayerMask groundLayer;

    private Rigidbody2D rigidBody;
    private bool isGrounded;
    private float horizontalInput;

    private void Awake()
    {
        rigidBody = GetComponent<Rigidbody2D>();
    }

    private void Update()
    {
        horizontalInput = Input.GetAxisRaw("Horizontal");

        if (Input.GetKeyDown(KeyCode.Space) && isGrounded)
        {
            rigidBody.linearVelocity = new Vector2(rigidBody.linearVelocity.x, jumpForce);
        }
    }

    private void FixedUpdate()
    {
        CheckGround();

        Vector2 velocity = rigidBody.linearVelocity;
        velocity.x = horizontalInput * moveSpeed;
        rigidBody.linearVelocity = velocity;
    }

    private void CheckGround()
    {
        if (groundCheck == null)
        {
            isGrounded = false;
            return;
        }

        isGrounded = Physics2D.OverlapCircle(groundCheck.position, groundCheckRadius, groundLayer);
    }

    private void OnDrawGizmosSelected()
    {
        if (groundCheck == null)
        {
            return;
        }

        Gizmos.color = Color.green;
        Gizmos.DrawWireSphere(groundCheck.position, groundCheckRadius);
    }
}
